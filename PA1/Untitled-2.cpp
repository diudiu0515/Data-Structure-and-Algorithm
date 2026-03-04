#include <iostream>
#include <cstring>
using namespace std;

const int MAXN = 501000;
const int MAXK = 110;
const int INF = 0x3f3f3f3f;

char a[MAXN], b[MAXN];
int dp[2][2 * MAXK + 10];

int main() {
    int m, n, k;
    scanf("%d%d%d", &m, &n, &k);
    scanf("%s%s", a, b);
    
    if (abs(m - n) > k) {
        printf("-1\n");
        return 0;
    }
    
    // 初始化
    int total = 2 * k + 1;
    for (int j = 0; j <= total; j++) {
        dp[0][j] = INF;
    }
    dp[0][k] = 0;  // 初始状态：处理了0个a字符，0个b字符
    
    for (int i = 0; i <= m; i++) {
        int cur = i & 1;
        int nxt = cur ^ 1;
        
        // 初始化下一行
        for (int j = 0; j <= total; j++) {
            dp[nxt][j] = INF;
        }
        
        // 当前行有效的j范围（在b中的位置）
        int start_j = max(0, i - k);
        int end_j = min(n, i + k);
        
        for (int j = start_j; j <= end_j; j++) {
            int d = j - i + k;  // 映射到数组索引
            if (dp[cur][d] == INF) continue;
            
            // 情况1：删除a[i]（如果还有a字符）
            if (i < m) {
                int new_d = d - 1;
                if (new_d >= 0 && new_d <= total) {
                    dp[nxt][new_d] = min(dp[nxt][new_d], dp[cur][d] + 1);
                }
            }
            
            // 情况2：插入b[j]（如果还有b字符）  
            if (j < n) {
                int new_d = d + 1;
                if (new_d >= 0 && new_d <= total) {
                    dp[cur][new_d] = min(dp[cur][new_d], dp[cur][d] + 1);
                }
            }
            
            // 情况3：匹配当前字符（如果字符相同且都还有字符）
            if (i < m && j < n && a[i] == b[j]) {
                dp[nxt][d] = min(dp[nxt][d], dp[cur][d]);
            }
        }
        
        // 处理插入操作的传播（同一行内向右传播）
        for (int j = start_j; j <= end_j; j++) {
            int d = j - i + k;
            if (d + 1 <= total) {
                dp[cur][d + 1] = min(dp[cur][d + 1], dp[cur][d] + 1);
            }
        }
    }
    
    int result = INF;
    // 检查最终状态：处理了m个a字符，n个b字符
    int final_d = n - m + k;
    if (final_d >= 0 && final_d <= total) {
        result = dp[m & 1][final_d];
    }
    
    if (result <= k) {
        printf("%d\n", result);
    } else {
        printf("-1\n");
    }
    
    return 0;
}