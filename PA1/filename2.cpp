#include <iostream>
#include <cstring>
#include <cstdio>
using namespace std;

const int MAXN = 501100;
const int INF = 0x3f3f3f3f;

char a[MAXN], b[MAXN];
int m, n, k;

int calculateMinTime() {
    // 使用两行DP，dp[cur][d] 表示处理到a的前i个字符，b的前j个字符，其中d = j-i+k
    int* dp[2];
    dp[0] = new int[2 * k + 3];
    dp[1] = new int[2 * k + 3];
    
    // 初始化
    for (int i = 0; i <= 2 * k + 2; i++) {
        dp[0][i] = INF;
        dp[1][i] = INF;
    }
    dp[0][k] = 0;  // 初始状态：a处理0个字符，b处理0个字符
    
    for (int i = 0; i <= m; i++) {
        int cur = i & 1;
        int nxt = cur ^ 1;
        
        // 初始化下一行
        for (int j = 0; j <= 2 * k + 2; j++) {
            dp[nxt][j] = INF;
        }
        
        // 当前行有效的偏移量范围
        int start_d = max(-k, -i);
        int end_d = min(k, n - i);
        
        for (int d = start_d; d <= end_d; d++) {
            int j = i + d;
            int idx = d + k;
            
            if (dp[cur][idx] == INF) continue;
            
            // 如果还有字符可以匹配
            if (i < m && j < n) {
                if (a[i] == b[j]) {
                    // 字符匹配，直接前进
                    dp[nxt][idx] = min(dp[nxt][idx], dp[cur][idx]);
                } else {
                    // 字符不匹配，替换
                    dp[nxt][idx] = min(dp[nxt][idx], dp[cur][idx] + 1);
                }
            }
            
            // 删除a[i]（如果还有a字符）
            if (i < m) {
                int new_d = d - 1;
                int new_idx = new_d + k;
                if (new_d >= -k && new_d <= k) {
                    dp[nxt][new_idx] = min(dp[nxt][new_idx], dp[cur][idx] + 1);
                }
            }
            
            // 插入b[j]（如果还有b字符）
            if (j < n) {
                int new_d = d + 1;
                int new_idx = new_d + k;
                if (new_d >= -k && new_d <= k) {
                    dp[cur][new_idx] = min(dp[cur][new_idx], dp[cur][idx] + 1);
                }
            }
        }
        
        // 处理插入操作的后效性（同一行内的传播）
        for (int d = start_d; d <= end_d; d++) {
            int idx = d + k;
            if (d < k && dp[cur][idx + 1] != INF) {
                dp[cur][idx] = min(dp[cur][idx], dp[cur][idx + 1]);
            }
        }
    }
    
    // 检查结果
    int result_d = n - m;
    int result = INF;
    if (abs(result_d) <= k) {
        result = dp[m & 1][result_d + k];
    }
    
    delete[] dp[0];
    delete[] dp[1];
    
    return result;
}

int main() {
    scanf("%d %d %d", &m, &n, &k);
    scanf("%s %s", a, b);
    
    if (abs(m - n) > k) {
        printf("-1\n");
        return 0;
    }
    
    int result = calculateMinTime();
    
    if (result <= k) {
        printf("%d\n", result);
    } else {
        printf("-1\n");
    }
    
    return 0;
}