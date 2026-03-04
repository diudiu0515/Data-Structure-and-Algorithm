#include <cstdio>
#include <cstdlib>

const int MAXN = 1000005;

int n, m, K, q;
int a[MAXN];

struct TreapNode {
    int val, size, priority;
    TreapNode *left, *right;
    
    TreapNode(int v) : val(v), size(1), priority(rand()), left(0), right(0) {}
    
    void update() {
        size = 1;
        if (left) size += left->size;
        if (right) size += right->size;
    }
};

// 保持原递归版本
TreapNode* merge(TreapNode* a, TreapNode* b) {
    if (!a) return b;
    if (!b) return a;
    
    if (a->priority > b->priority) {
        a->right = merge(a->right, b);
        a->update();
        return a;
    } else {
        b->left = merge(a, b->left);
        b->update();
        return b;
    }
}

void split(TreapNode* t, int val, TreapNode*& a, TreapNode*& b) {
    if (!t) {
        a = b = 0;
        return;
    }
    
    if (t->val <= val) {
        a = t;
        split(t->right, val, a->right, b);
        a->update();
    } else {
        b = t;
        split(t->left, val, a, b->left);
        b->update();
    }
}

// **关键修改：查询第k大需要检查边界**
int query_kth(TreapNode* root, int k) {
    if (!root || k <= 0 || k > root->size) return -1;
    
    TreapNode* cur = root;
    while (cur) {
        int right_size = cur->right ? cur->right->size : 0;
        
        if (right_size >= k) {
            cur = cur->right;
        } else if (right_size + 1 == k) {
            return cur->val;
        } else {
            k -= right_size + 1;
            cur = cur->left;
        }
    }
    return -1;
}

// 并查集
int fa[MAXN], sz[MAXN];
TreapNode* treap[MAXN];

int find(int x) {
    while (fa[x] != x) {
        fa[x] = fa[fa[x]];
        x = fa[x];
    }
    return x;
}

// 插入节点
void insert_node(TreapNode*& root, int val) {
    TreapNode *a, *b;
    split(root, val, a, b);
    root = merge(merge(a, new TreapNode(val)), b);
}

// **关键修改：更好的Treap合并方法**
void collect_and_insert(TreapNode* src, TreapNode*& dest) {
    if (!src) return;
    
    // 递归收集并插入（保持简单）
    collect_and_insert(src->left, dest);
    collect_and_insert(src->right, dest);
    
    // 插入当前节点值
    insert_node(dest, src->val);
    
    // 删除节点
    delete src;
}

// 合并连通块
void union_blocks(int x, int y) {
    int rx = find(x);
    int ry = find(y);
    
    if (rx == ry) return;
    
    // **关键修改：按Treap大小合并，而不是连通块大小**
    if (treap[rx]->size < treap[ry]->size) {
        int temp = rx;
        rx = ry;
        ry = temp;
    }
    
    fa[ry] = rx;
    sz[rx] += sz[ry];
    
    // 合并Treap（小树合并到大树）
    collect_and_insert(treap[ry], treap[rx]);
    treap[ry] = 0;
}

int main() {
    if (scanf("%d %d %d %d", &n, &m, &K, &q) != 4) return 0;
    
    for (int i = 1; i <= n; i++) {
        if (scanf("%d", &a[i]) != 1) return 0;
    }
    
    // 初始化
    for (int i = 1; i <= n; i++) {
        fa[i] = i;
        sz[i] = 1;
        treap[i] = new TreapNode(a[i]);
    }
    
    // 初始边
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        union_blocks(u, v);
    }
    
    // 处理操作
    while (q--) {
        int op;
        if (scanf("%d", &op) != 1) return 0;
        
        if (op == 1) {
            int u, v;
            if (scanf("%d %d", &u, &v) != 2) return 0;
            union_blocks(u, v);
        } else {
            int u;
            if (scanf("%d", &u) != 1) return 0;
            int r = find(u);
            
            if (sz[r] < K) {
                printf("-1\n");
            } else {
                int result = query_kth(treap[r], K);
                printf("%d\n", result);
            }
        }
    }
    
    return 0;
}