#include <cstdio>
#include <cstring>

const int MAXN = 1000005;
const int MAXV = 1000005; // 离散化后值域

int n, m, K, q;
int a[MAXN];           // 原始权值
int sorted[MAXN];      // 排序后的权值用于离散化
int rank[MAXN];        // 离散化后的权值（1-based）
int parent[MAXN];      // 并查集父节点
int root[MAXN];        // 每个连通块对应的线段树根
int sz[MAXN];          // 每个连通块大小

// 动态开点线段树
struct Node {
    int l, r, sum;
} tree[MAXN * 4 * 20]; // 开足够大
int nodeCnt = 0;

// 并查集查找
int find(int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

// 线段树更新
void update(int &rt, int l, int r, int pos, int val) {
    if (!rt) rt = ++nodeCnt;
    tree[rt].sum += val;
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (pos <= mid) update(tree[rt].l, l, mid, pos, val);
    else update(tree[rt].r, mid + 1, r, pos, val);
}

// 线段树合并
int merge(int x, int y, int l, int r) {
    if (!x || !y) return x | y;
    if (l == r) {
        tree[x].sum += tree[y].sum;
        return x;
    }
    int mid = (l + r) >> 1;
    tree[x].l = merge(tree[x].l, tree[y].l, l, mid);
    tree[x].r = merge(tree[x].r, tree[y].r, mid + 1, r);
    tree[x].sum = tree[tree[x].l].sum + tree[tree[x].r].sum;
    return x;
}

// 查询第k大
int query(int rt, int l, int r, int k) {
    if (tree[rt].sum < k) return -1; // 不足k个
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int rightSum = tree[tree[rt].r].sum;
    if (k <= rightSum) {
        return query(tree[rt].r, mid + 1, r, k);
    } else {
        return query(tree[rt].l, l, mid, k - rightSum);
    }
}

// 归并排序（不用algorithm）
void mergeSort(int arr[], int l, int r) {
    if (l >= r) return;
    int mid = (l + r) >> 1;
    mergeSort(arr, l, mid);
    mergeSort(arr, mid + 1, r);
    
    static int temp[MAXN];
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }
    while (i <= mid) temp[k++] = arr[i++];
    while (j <= r) temp[k++] = arr[j++];
    for (i = l; i <= r; i++) arr[i] = temp[i];
}

// 离散化
void compress() {
    for (int i = 1; i <= n; i++) sorted[i] = a[i];
    mergeSort(sorted, 1, n);
    int cnt = 1;
    for (int i = 2; i <= n; i++) {
        if (sorted[i] != sorted[cnt]) sorted[++cnt] = sorted[i];
    }
    // 二分查找每个值的位置
    for (int i = 1; i <= n; i++) {
        int l = 1, r = cnt;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (sorted[mid] == a[i]) {
                rank[i] = mid;
                break;
            } else if (sorted[mid] < a[i]) {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
    }
}

// 初始化
void init() {
    nodeCnt = 0;
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
        root[i] = 0;
        update(root[i], 1, n, rank[i], 1);
    }
}

// 合并两个连通块
void mergeSet(int u, int v) {
    u = find(u);
    v = find(v);
    if (u == v) return;
    // 启发式合并：小的合并到大的
    if (sz[u] < sz[v]) {
        int t = u; u = v; v = t;
    }
    root[u] = merge(root[u], root[v], 1, n);
    parent[v] = u;
    sz[u] += sz[v];
}

int main() {
    scanf("%d %d %d %d", &n, &m, &K, &q);
    for (int i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
    }
    
    // 离散化
    compress();
    
    // 初始化并查集和线段树
    init();
    
    // 初始边
    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        mergeSet(u, v);
    }
    
    // 处理操作
    while (q--) {
        int op, u, v;
        scanf("%d", &op);
        if (op == 1) {
            scanf("%d %d", &u, &v);
            mergeSet(u, v);
        } else {
            scanf("%d", &u);
            int rt = find(u);
            if (sz[rt] < K) {
                printf("-1\n");
            } else {
                int idx = query(root[rt], 1, n, K);
                if (idx == -1) printf("-1\n");
                else printf("%d\n", sorted[idx]);
            }
        }
    }
    
    return 0;
}