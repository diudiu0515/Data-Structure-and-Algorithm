#include <iostream>
#include <cstring>
#include <cctype>

const int MOD = 1000000007;
const int MAX_DEG = 64;

struct Poly {
    long long coef[MAX_DEG + 1];
    
    Poly() { reset(); }
    
    void reset() {
        for (int i = 0; i <= MAX_DEG; i++) {
            coef[i] = 0;
        }
    }
};

void poly_add(const Poly& a, const Poly& b, Poly& result) {
    for (int i = 0; i <= MAX_DEG; i++) {
        result.coef[i] = (a.coef[i] + b.coef[i]) % MOD;
    }
}

void poly_sub(const Poly& a, const Poly& b, Poly& result) {
    for (int i = 0; i <= MAX_DEG; i++) {
        result.coef[i] = (a.coef[i] - b.coef[i] + MOD) % MOD;
    }
}

void poly_mul(const Poly& a, const Poly& b, Poly& result) {
    Poly temp;
    for (int i = 0; i <= MAX_DEG; i++) {
        if (a.coef[i] == 0) continue;
        for (int j = 0; j <= MAX_DEG - i; j++) {
            if (b.coef[j] == 0) continue;
            int idx = i + j;
            if (idx <= MAX_DEG) {
                temp.coef[idx] = (temp.coef[idx] + a.coef[i] * b.coef[j]) % MOD;
            }
        }
    }
    result = temp;
}

void poly_pow(const Poly& a, int k, Poly& result) {
    if (k == 0) {
        result.reset();
        result.coef[0] = 1;
        return;
    }
    if (k == 1) {
        result = a;
        return;
    }
    
    Poly base = a;
    Poly temp;
    temp.coef[0] = 1;
    
    while (k > 0) {
        if (k & 1) {
            Poly new_temp;
            poly_mul(temp, base, new_temp);
            temp = new_temp;
        }
        k >>= 1;
        if (k > 0) {
            Poly new_base;
            poly_mul(base, base, new_base);
            base = new_base;
        }
    }
    result = temp;
}

enum TokenType { NUM, VAR, ADD, SUB, MUL, POW, LPAR, RPAR, END };

struct Token {
    TokenType type;
    long long value;
    
    Token() : type(END), value(0) {}
    Token(TokenType t, long long v = 0) : type(t), value(v) {}
};

const int MAX_TOKEN_COUNT = 1000000;
Token tokens[MAX_TOKEN_COUNT];
int tokenCount = 0;
int tokenPos = 0;

void tokenize(const char* s) {
    tokenCount = 0;
    tokenPos = 0;
    int len = strlen(s);
    
    for (int i = 0; i < len; ) {
        if (tokenCount >= MAX_TOKEN_COUNT - 1) break;
        
        char c = s[i];
        
        if (std::isdigit(c)) {
            long long num = 0;
            while (i < len && std::isdigit(s[i])) {
                num = num * 10 + (s[i] - '0');
                i++;
            }
            tokens[tokenCount++] = Token(NUM, num);
            
            if (i < len && (s[i] == '(' || s[i] == 'x')) {
                tokens[tokenCount++] = Token(MUL);
            }
        } else if (c == 'x') {
            tokens[tokenCount++] = Token(VAR);
            i++;
            
            if (i < len && (s[i] == '(' || s[i] == 'x' || std::isdigit(s[i]))) {
                tokens[tokenCount++] = Token(MUL);
            }
        } else if (c == '+') {
            tokens[tokenCount++] = Token(ADD);
            i++;
        } else if (c == '-') {
            tokens[tokenCount++] = Token(SUB);
            i++;
        } else if (c == '*') {
            tokens[tokenCount++] = Token(MUL);
            i++;
        } else if (c == '^') {
            tokens[tokenCount++] = Token(POW);
            i++;
        } else if (c == '(') {
            tokens[tokenCount++] = Token(LPAR);
            i++;
        } else if (c == ')') {
            tokens[tokenCount++] = Token(RPAR);
            i++;
            
            if (i < len && (s[i] == '(' || s[i] == 'x' || std::isdigit(s[i]))) {
                tokens[tokenCount++] = Token(MUL);
            }
        } else {
            i++;
        }
    }
    tokens[tokenCount] = Token(END);
}

Token peekToken() {
    if (tokenPos >= tokenCount) return Token(END);
    return tokens[tokenPos];
}

Token consumeToken() {
    if (tokenPos >= tokenCount) return Token(END);
    return tokens[tokenPos++];
}

// 完全迭代的表达式解析 - 使用运算符优先级解析
const int MAX_STACK = 1000000;

bool parse_expression(Poly& result) {
    Poly val_stack[MAX_STACK];
    TokenType op_stack[MAX_STACK];
    int val_top = -1, op_top = -1;
    
    auto precedence = [](TokenType op) {
        switch (op) {
            case ADD: case SUB: return 1;
            case MUL: return 2;
            case POW: return 3;
            default: return 0;
        }
    };
    
    auto apply_operator = [&]() -> bool {
        if (val_top < 1) return false;
        if (op_top < 0) return false;
        
        Poly b = val_stack[val_top--];
        Poly a = val_stack[val_top--];
        TokenType op = op_stack[op_top--];
        Poly res;
        
        switch (op) {
            case ADD: poly_add(a, b, res); break;
            case SUB: poly_sub(a, b, res); break;
            case MUL: poly_mul(a, b, res); break;
            case POW:
                if (b.coef[0] < 0 || b.coef[0] > 100) return false;
                for (int i = 1; i <= MAX_DEG; i++) {
                    if (b.coef[i] != 0) return false;
                }
                poly_pow(a, (int)b.coef[0], res);
                break;
            default: return false;
        }
        val_stack[++val_top] = res;
        return true;
    };
    
    bool expect_operand = true;
    
    while (true) {
        Token token = peekToken();
        if (token.type == END) break;
        
        if (expect_operand) {
            // 处理操作数
            if (token.type == NUM) {
                consumeToken();
                Poly p;
                p.reset();
                p.coef[0] = token.value % MOD;
                val_stack[++val_top] = p;
                expect_operand = false;
            } else if (token.type == VAR) {
                consumeToken();
                Poly p;
                p.reset();
                p.coef[1] = 1;
                val_stack[++val_top] = p;
                expect_operand = false;
            } else if (token.type == LPAR) {
                consumeToken();
                op_stack[++op_top] = LPAR;
            } else if (token.type == SUB) {
                // 一元负号：推入0
                consumeToken();
                Poly zero;
                zero.reset();
                val_stack[++val_top] = zero;
                op_stack[++op_top] = SUB;
            } else {
                return false;
            }
        } else {
            // 处理运算符
            if (token.type == ADD || token.type == SUB || token.type == MUL || token.type == POW) {
                int curr_prec = precedence(token.type);
                
                // 处理优先级
                while (op_top >= 0 && op_stack[op_top] != LPAR) {
                    TokenType top_op = op_stack[op_top];
                    int top_prec = precedence(top_op);
                    
                    if ((token.type != POW && curr_prec <= top_prec) || 
                        (token.type == POW && curr_prec < top_prec)) {
                        if (!apply_operator()) return false;
                    } else {
                        break;
                    }
                }
                
                consumeToken();
                op_stack[++op_top] = token.type;
                expect_operand = true;
            } else if (token.type == RPAR) {
                consumeToken();
                while (op_top >= 0 && op_stack[op_top] != LPAR) {
                    if (!apply_operator()) return false;
                }
                if (op_top < 0 || op_stack[op_top] != LPAR) return false;
                op_top--; // 弹出左括号
                expect_operand = false;
            } else {
                break;
            }
        }
    }
    
    // 处理剩余运算符
    while (op_top >= 0) {
        if (op_stack[op_top] == LPAR) return false;
        if (!apply_operator()) return false;
    }
    
    if (val_top != 0) return false;
    result = val_stack[0];
    return true;
}

int main() {
    static char input[1000000];
    if (!std::cin.getline(input, sizeof(input))) {
        std::cout << "0\n";
        return 0;
    }
    
    if (strlen(input) == 0) {
        std::cout << "0\n";
        return 0;
    }
    
    tokenize(input);
    
    Poly result;
    if (parse_expression(result)) {
        int highest = -1;
        for (int i = MAX_DEG; i >= 0; i--) {
            if (result.coef[i] != 0) {
                highest = i;
                break;
            }
        }
        
        if (highest == -1) {
            std::cout << "0\n";
        } else {
            for (int i = highest; i >= 0; i--) {
                long long coef = result.coef[i] % MOD;
                if (coef < 0) coef += MOD;
                std::cout << coef;
                if (i > 0) std::cout << " ";
            }
            std::cout << "\n";
        }
    } else {
        std::cout << "0\n";
    }
    
    return 0;
}