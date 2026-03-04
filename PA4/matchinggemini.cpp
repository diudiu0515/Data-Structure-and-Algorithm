#include <iostream>

using namespace std;

// 内存限制 256MB，以下数组约占 2000*1000*8*2 = 32MB，安全。
typedef unsigned long long ull;

const int MAXM = 2005;
const int MAXN = 1005;
const ull B1 = 131; // 行 Base
const ull B2 = 23333; // 列 Base

static char T[MAXM][MAXN];
static char P[105][105];
static ull rowH[MAXM][MAXN];
static ull subH[MAXM][MAXN];
static ull p1[MAXN];
static ull p2[MAXM];

int main() {
    // 提速 I/O
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int M, N, m, n, k;
    if (!(cin >> M >> N >> m >> n >> k)) return 0;

    // 读入大矩阵
    for (int i = 0; i < M; ++i) {
        cin >> T[i];
    }

    // 预处理幂次
    p1[0] = 1;
    for (int i = 1; i <= N; ++i) p1[i] = p1[i - 1] * B1;
    p2[0] = 1;
    for (int i = 1; i <= M; ++i) p2[i] = p2[i - 1] * B2;

    // 1. 预处理大矩阵的行哈希
    for (int i = 0; i < M; ++i) {
        ull h = 0;
        for (int j = 0; j < n; ++j) h = h * B1 + (ull)T[i][j];
        rowH[i][0] = h;
        for (int j = 1; j <= N - n; ++j) {
            h = h * B1 + (ull)T[i][j + n - 1] - (ull)T[i][j - 1] * p1[n];
            rowH[i][j] = h;
        }
    }

    // 2. 预处理大矩阵的二维子矩阵哈希 (m * n)
    for (int j = 0; j <= N - n; ++j) {
        ull h = 0;
        for (int i = 0; i < m; ++i) h = h * B2 + rowH[i][j];
        subH[0][j] = h;
        for (int i = 1; i <= M - m; ++i) {
            h = h * B2 + rowH[i + m - 1][j] - rowH[i - 1][j] * p2[m];
            subH[i][j] = h;
        }
    }

    // 3. 循环处理 K 个目标矩阵
    while (k--) {
        ull targetH = 0;
        for (int i = 0; i < m; ++i) {
            cin >> P[i];
            ull prh = 0;
            for (int j = 0; j < n; ++j) prh = prh * B1 + (ull)P[i][j];
            targetH = targetH * B2 + prh;
        }

        int count = 0;
        // 关键点：对于 10^9 级别的比较，尽量减少循环内的冗余计算
        int limitI = M - m;
        int limitJ = N - n;
        for (int i = 0; i <= limitI; ++i) {
            // 局部指针优化，虽然编译器通常会自动处理
            ull* row = subH[i];
            for (int j = 0; j <= limitJ; ++j) {
                if (row[j] == targetH) {
                    count++;
                }
            }
        }
        cout << count << "\n";
    }

    return 0;
}