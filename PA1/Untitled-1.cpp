#include <iostream>
#include <cstring>
using namespace std;

const int MAXN = 501000;
const int MAXK = 110;

char a[MAXN], b[MAXN];
int dp[2][2 * MAXK + 10];

int constrainedLCS(int m, int n, int k) {
    int total = 2 * k + 1;
    
    // 初始化
    for (int d = 0; d <= total; d++) {
        dp[0][d] = 0;
    }
    
    for (int i = 1; i <= m; i++) {
        int cur = i & 1;
        int prev = cur ^ 1;
        
        // 初始化当前行
        for (int d = 0; d <= total; d++) {
            dp[cur][d] = 0;
        }
        
        int start_j = max(1, i - k);
        int end_j = min(n, i + k);
        
        for (int j = start_j; j <= end_j; j++) {
            int d = j - i + k;
            
            if (a[i-1] == b[j-1]) {
                // 匹配的情况
                if (d > 0) {
                    dp[cur][d] = dp[prev][d-1] + 1;
                } else {
                    dp[cur][d] = 1;  // 边界情况
                }
            } else {
                // 不匹配的情况
                int from_top = (d >= 0 && d <= total) ? dp[prev][d] : 0;
                int from_left = (d > 0) ? dp[cur][d-1] : 0;
                dp[cur][d] = max(from_top, from_left);
            }
        }
    }
    
    return dp[m & 1][n - m + k];
}

int main() {
    int m, n, k;
    scanf("%d%d%d", &m, &n, &k);
    scanf("%s%s", a, b);
    
    if (abs(m - n) > k) {
        printf("-1\n");
        return 0;
    }
    
    int lcs = constrainedLCS(m, n, k);
    int time = m + n - 2 * lcs;
    
    if (time <= k) {
        printf("%d\n", time);
    } else {
        printf("-1\n");
    }
    
    return 0;
}