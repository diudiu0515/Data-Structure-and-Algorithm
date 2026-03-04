#include <iostream>
#include <cstring>
#include <cctype>

const int MOD = 1000000007;

struct Poly {
    long long coef[70];
    
    Poly(){reset();}
    
    void reset(){
        for(int i=0;i<=64;i++) {
            coef[i]=0;
        }
    }
};

void poly_add(const Poly& a,const Poly& b,Poly& result){
    for(int i=0;i<=64;i++){
        result.coef[i]=(a.coef[i]+b.coef[i])%MOD;
    }
}

void poly_sub(const Poly& a, const Poly& b, Poly& result){
    for(int i=0;i<=64;i++){
        result.coef[i]=(a.coef[i]-b.coef[i]+MOD)%MOD;
    }
}

void poly_mul(const Poly& a,const Poly& b,Poly& result){
    Poly temp;
    for(int i=0;i<=64;i++){
        if(a.coef[i]==0) continue;
        for(int j=0;j<=64-i;j++){
            if(b.coef[j]==0) continue;
            int idx=i+j;
            if (idx<=64){
                temp.coef[idx]=(temp.coef[idx]+a.coef[i]*b.coef[j])%MOD;
            }
        }
    }
    result = temp;
}

void poly_pow(const Poly& a,int k,Poly& result){
    if(k==0){
        result.reset();
        result.coef[0]=1;
        return;
    }
    if(k==1){
        result=a;
        return;
    }
    
    Poly base=a;
    Poly temp;
    temp.coef[0]=1;
    
    while(k>0){
        if(k&1){
            Poly new_temp;
            poly_mul(temp,base,new_temp);
            temp=new_temp;
        }
        k>>=1;
        if(k>0){
            Poly new_base;
            poly_mul(base,base,new_base);
            base=new_base;
        }
    }
    result=temp;
}

enum TokenType{NUM,VAR,ADD,SUB,MUL,POW,LPAR,RPAR,END};

struct Token {
    TokenType type;
    long long value;
    Token():type(END),value(0){}
    Token(TokenType t,long long v=0):type(t),value(v){}
};

Token tokens[2000005];
int tokenCount = 0;
int tokenPos = 0;

void tokenize(const char* s) {
    tokenCount = 0;
    tokenPos = 0;
    int len = strlen(s);
    
    for(int i=0;i<len;){
        if (tokenCount>=2000005-1) break;
        char c=s[i];
        if(std::isdigit(c)){
            long long num=0;
            while(i<len&&std::isdigit(s[i])){
                num=num*10+(s[i]-'0');
                i++;
            }
            tokens[tokenCount++]=Token(NUM, num);
            if (i < len && (s[i] == '(' || s[i] == 'x')) {
                tokens[tokenCount++] = Token(MUL);
            }//处理隐式乘法
        }else if(c=='x'){
            tokens[tokenCount++]=Token(VAR);
            i++;   
            if(i<len && (s[i]=='(' || s[i]=='x' ||std::isdigit(s[i]))){
                tokens[tokenCount++]=Token(MUL);
            }
        } else if(c=='+'){
            tokens[tokenCount++]=Token(ADD);
            i++;
        } else if(c=='-'){
            tokens[tokenCount++]=Token(SUB);
            i++;
        } else if(c=='*'){
            tokens[tokenCount++]=Token(MUL);
            i++;
        } else if(c=='^'){
            tokens[tokenCount++]=Token(POW);
            i++;
        } else if(c=='('){
            tokens[tokenCount++]=Token(LPAR);
            i++;
        } else if(c==')'){
            tokens[tokenCount++]=Token(RPAR);
            i++;
            if (i<len && (s[i]=='(' || s[i]=='x' ||std::isdigit(s[i]))){
                tokens[tokenCount++]=Token(MUL);
            }
        }else{
            i++;
        }
    }
    tokens[tokenCount]=Token(END);
}
bool parse_expression(Poly& result);

Token peekToken(){
    if (tokenPos>=tokenCount) return Token(END);
    return tokens[tokenPos];
}

Token consumeToken(){
    if(tokenPos>=tokenCount) return Token(END);
    return tokens[tokenPos++];
}

bool parse_primary(Poly& result){
    Token t=peekToken();
    
    if (t.type==NUM){
        consumeToken();
        result.reset();
        result.coef[0]=t.value%MOD;
        return true;
    } else if(t.type==VAR){
        consumeToken();
        result.reset();
        result.coef[1]=1;
        return true;
    } else if(t.type==LPAR){
        consumeToken();
        if(!parse_expression(result)){
            return false;
        }
        if (peekToken().type!=RPAR){
            return false;
        }
        consumeToken();
        return true;
    } else{
        result.reset();
        return false;
    }
}

bool parse_power(Poly& result){
    if(!parse_primary(result)){
        return false;
    }
    while (peekToken().type==POW){
        consumeToken();
        Token t=peekToken();
        if(t.type!=NUM){
            return false;
        }
        int exponent=t.value;
        if(exponent<0 || exponent>100){
            return false;
        }
        consumeToken();
        Poly temp;
        poly_pow(result,exponent,temp);
        result=temp;
    }
    return true;
}

bool parse_term(Poly& result){
    if(!parse_power(result)){
        return false;
    }
    while(peekToken().type==MUL){
        consumeToken();
        Poly right;
        if(!parse_power(right)){
            return false;
        }
        Poly temp;
        poly_mul(result,right,temp);
        result=temp;
    }
    return true;
}

bool parse_expression(Poly& result){
    if(!parse_term(result)){
        return false;
    }
    while(true){
        Token t=peekToken();
        if(t.type==ADD){
            consumeToken();
            Poly right;
            if(!parse_term(right)){
                return false;
            }
            Poly temp;
            poly_add(result,right,temp);
            result=temp;
        }else if(t.type==SUB){
            consumeToken();
            Poly right;
            if(!parse_term(right)){
                return false;
            }
            Poly temp;
            poly_sub(result,right,temp);
            result=temp;
        }else{
            break;
        }
    }
    return true;
}

int main(){
    static char input[1000000];
    if(!std::cin.getline(input, sizeof(input))){
        printf("0\n");
        return 0;
    }
    if(strlen(input)==0){
        printf("0\n");
        return 0;
    }
    tokenize(input);
    Poly result;
    if(parse_expression(result)){
        int highest=-1;
        for(int i=64;i>=0;i--){
            if(result.coef[i]!=0){
                highest=i;
                break;
            }
        }
        if(highest==-1){
            printf("0\n");
        }else{
            for(int i=highest;i>=0;i--){
                long long coef=result.coef[i]%MOD;
                if(coef<0) coef+=MOD;
                printf("%lld",coef);
                if(i>0) printf(" ");
            }
            printf("\n");
        }
    }else{
        printf("0\n");
    }
    return 0;
}