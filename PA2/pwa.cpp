#include <cstdio>
#include <cstring>
#include <cctype>

const long long M = 1000000007;
const int MAXN = 1000005;
const int MAX_DEG = 64;

// ---------------- 多项式结构与运算 ----------------
struct Poly {
    long long c[MAX_DEG+1];
    int deg;
};

void initPoly(Poly &p, int d=0) {
    for (int i=0;i<=MAX_DEG;i++) p.c[i]=0;
    p.deg = d;
}

Poly makeConst(long long v) {
    Poly p; initPoly(p,0);
    p.c[0] = (v % M + M) % M;
    return p;
}

Poly makeX() {
    Poly p; initPoly(p,1);
    p.c[1] = 1;
    return p;
}

Poly addPoly(const Poly &A, const Poly &B) {
    Poly R; initPoly(R);
    R.deg = (A.deg > B.deg ? A.deg : B.deg);
    for (int i=0;i<=R.deg;i++) {
        long long ai = (i<=A.deg?A.c[i]:0);
        long long bi = (i<=B.deg?B.c[i]:0);
        R.c[i] = (ai + bi) % M;
    }
    return R;
}

Poly subPoly(const Poly &A, const Poly &B) {
    Poly R; initPoly(R);
    R.deg = (A.deg > B.deg ? A.deg : B.deg);
    for (int i=0;i<=R.deg;i++) {
        long long ai = (i<=A.deg?A.c[i]:0);
        long long bi = (i<=B.deg?B.c[i]:0);
        R.c[i] = (ai - bi) % M;
        if (R.c[i]<0) R.c[i]+=M;
    }
    return R;
}

Poly mulPoly(const Poly &A, const Poly &B) {
    Poly R; initPoly(R);
    int degR = A.deg + B.deg;
    if (degR > MAX_DEG) degR = MAX_DEG;
    R.deg = degR;
    for (int i=0;i<=A.deg;i++) {
        if (!A.c[i]) continue;
        for (int j=0;j<=B.deg;j++) {
            if (!B.c[j]) continue;
            int k=i+j;
            if (k>MAX_DEG) continue;
            __int128 tmp = (__int128)A.c[i]*B.c[j] + R.c[k];
            R.c[k] = (long long)(tmp % M);
        }
    }
    return R;
}

Poly powPoly(Poly base,int exp) {
    Poly res=base;
    for (int i=1;i<exp;i++) {
        res = mulPoly(res,base);
    }
    return res;
}

// ---------------- Token 定义 ----------------
enum TokType { T_NUM, T_X, T_OP, T_LP, T_RP };
struct Token {
    TokType t;
    long long val;
    char op;
};

// ---------------- 栈 ----------------
char opStack[MAXN]; int opTop=0;
Poly valStack[MAXN]; int valTop=0;

int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}
bool is_left_assoc(char op) { return true; }

void apply_op(char op) {
    if (valTop<2) return;
    Poly rhs = valStack[--valTop];
    Poly lhs = valStack[--valTop];
    Poly res;
    if (op=='+') res = addPoly(lhs,rhs);
    else if (op=='-') res = subPoly(lhs,rhs);
    else if (op=='*') res = mulPoly(lhs,rhs);
    else if (op=='^') {
        int exp = (int)rhs.c[0];
        if (exp<=0) exp=1;
        res = powPoly(lhs,exp);
    }
    valStack[valTop++] = res;
}

// ---------------- 分词与插入乘号 ----------------
Token raw[MAXN], ins[MAXN];
int rawN, insN;

void tokenize(const char *buf, int n) {
    rawN = 0;
    for (int i=0;i<n;) {
        char ch=buf[i];
        if (isdigit(ch)) {
            long long v=0;
            int j=i;
            while (j<n && isdigit(buf[j])) {
                v = v*10 + (buf[j]-'0');
                j++;
            }
            raw[rawN++] = {T_NUM,v,0};
            i=j;
        } else if (ch=='x') { raw[rawN++]={T_X,0,0}; i++; }
        else if (ch=='(') { raw[rawN++]={T_LP,0,0}; i++; }
        else if (ch==')') { raw[rawN++]={T_RP,0,0}; i++; }
        else { raw[rawN++]={T_OP,0,ch}; i++; }
    }
}

void insertMul() {
    insN=0;
    for (int i=0;i<rawN;i++) {
        ins[insN++] = raw[i];
        if (i+1<rawN) {
            TokType L=raw[i].t, R=raw[i+1].t;
            bool need=false;
            if (R==T_LP && (L==T_NUM||L==T_X||L==T_RP)) need=true;
            else if (R==T_X && (L==T_NUM||L==T_RP)) need=true;
            if (need) ins[insN++]={T_OP,0,'*'};
        }
    }
}

// ---------------- 表达式求值 ----------------
Poly evaluate() {
    opTop=valTop=0;
    for (int i=0;i<insN;i++) {
        Token tk=ins[i];
        if (tk.t==T_NUM) valStack[valTop++]=makeConst(tk.val);
        else if (tk.t==T_X) valStack[valTop++]=makeX();
        else if (tk.t==T_LP) opStack[opTop++]='(';
        else if (tk.t==T_RP) {
            while (opTop>0 && opStack[opTop-1]!='(') apply_op(opStack[--opTop]);
            if (opTop>0 && opStack[opTop-1]=='(') opTop--;
        } else if (tk.t==T_OP) {
            char op=tk.op; int p=precedence(op);
            while (opTop>0) {
                char top=opStack[opTop-1];
                if (top=='(') break;
                int pt=precedence(top);
                if (pt>p || (pt==p && is_left_assoc(op))) {
                    apply_op(opStack[--opTop]);
                } else break;
            }
            opStack[opTop++]=op;
        }
    }
    while (opTop>0) apply_op(opStack[--opTop]);
    if (valTop>0) return valStack[valTop-1];
    return makeConst(0);
}

// ---------------- 输出 ----------------
void outputPoly(const Poly &res) {
    int deg=res.deg;
    while (deg>=0 && res.c[deg]==0) deg--;
    if (deg<0) { printf("0\n"); return; }
    for (int i=deg;i>=0;i--) {
        printf("%lld",res.c[i]);
        if (i!=0) printf(" ");
    }
    printf("\n");
}

// ---------------- main ----------------
int main() {
    static char buf[MAXN];
    fgets(buf,MAXN,stdin);
    int n=strlen(buf);
    if (buf[n-1]=='\n') buf[--n]=0;

    tokenize(buf,n);     // 分词
    insertMul();         // 插入隐式乘号
    Poly res=evaluate(); // 求值
    outputPoly(res);     // 输出结果
    return 0;
}
