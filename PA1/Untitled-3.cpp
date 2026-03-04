#include <iostream>
#include <cstring>
using namespace std;

const int MAXN = 501000;
const int MAXK = 110;
const int INF = 0x3f3f3f3f;

char a[MAXN], b[MAXN];

int calculateMinTime(int m, int n, int k) {
    if (abs(m - n) > k) {
        return -1;
    }
    
    int total = 2 * k + 1;
    int dp[2][2 * MAXK + 10];
    
    // 初始化
    for (int j = 0; j <= total; j++) {
        dp[0][j] = INF;
        dp[1][j] = INF;
    }
    dp[0][k] = 0;
    
    for (int i = 0; i <= m; i++) {
        int cur = i & 1;
        int nxt = cur ^ 1;
        
        // 初始化下一行
        for (int j = 0; j <= total; j++) {
            dp[nxt][j] = INF;
        }
        
        int start_d = max(0, k - i);
        int end_d = min(total, k + n - i);
        
        for (int d = start_d; d <= end_d; d++) {
            if (dp[cur][d] > k) continue;
            
            int j = i + d - k;
            
            // 匹配
            if (i < m && j < n && a[i] == b[j]) {
                dp[nxt][d] = min(dp[nxt][d], dp[cur][d]);
            }
            
            // 删除a[i]
            if (i < m && d > 0) {
                dp[nxt][d - 1] = min(dp[nxt][d - 1], dp[cur][d] + 1);
            }
            
            // 插入b[j]
            if (j < n && d < total) {
                dp[cur][d + 1] = min(dp[cur][d + 1], dp[cur][d] + 1);
            }
        }
        
        // 插入传播
        for (int d = start_d; d < end_d && d < total; d++) {
            dp[cur][d + 1] = min(dp[cur][d + 1], dp[cur][d] + 1);
        }
    }
    
    int result = dp[m & 1][n - m + k];
    return (result <= k) ? result : -1;
}

int main() {
    int m, n, k;
    scanf("%d%d%d", &m, &n, &k);
    scanf("%s%s", a, b);
    
    int result = calculateMinTime(m, n, k);
    printf("%d\n", result);
    
    return 0;
}