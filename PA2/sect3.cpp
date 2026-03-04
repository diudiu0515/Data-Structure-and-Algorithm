#include <iostream>
#include <cstring>
using namespace std;

const int MAXN = 1000005;

struct Node {
    int value;
    long long sum;
    int parent;
    int first_child;
    int next_sibling;
    int result;
    bool has_path;
} tree[MAXN];

int n;
int next_on_path[MAXN];  // 师承路径上的下一个节点

void compute_subtree_sums() {
    int stack[MAXN], order[MAXN];
    int top = -1, order_index = 0;
    
    stack[++top] = 1;
    while (top >= 0) {
        int u = stack[top--];
        order[order_index++] = u;
        
        int child = tree[u].first_child;
        while (child != 0) {
            stack[++top] = child;
            child = tree[child].next_sibling;
        }
    }
    
    for (int i = order_index - 1; i >= 0; i--) {
        int u = order[i];
        tree[u].sum = tree[u].value;
        int child = tree[u].first_child;
        while (child != 0) {
            tree[u].sum += tree[child].sum;
            child = tree[child].next_sibling;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    cin >> n;
    
    // 初始化
    for (int i = 1; i <= n; i++) {
        tree[i].parent = 0;
        tree[i].first_child = 0;
        tree[i].next_sibling = 0;
        tree[i].result = -1;
        tree[i].has_path = false;
        next_on_path[i] = -1;
    }
    
    // 读入树结构
    for (int i = 1; i <= n; i++) {
        int di;
        cin >> di;
        if (di > 0) {
            int prev = 0;
            for (int j = 0; j < di; j++) {
                int ch;
                cin >> ch;
                tree[ch].parent = i;
                
                if (j == 0) {
                    tree[i].first_child = ch;
                } else {
                    tree[prev].next_sibling = ch;
                }
                prev = ch;
            }
        }
    }
    
    // 读入内力值
    for (int i = 1; i <= n; i++) {
        cin >> tree[i].value;
    }
    
    compute_subtree_sums();
    
    // 确定正统弟子和构建师承路径
    for (int u = 1; u <= n; u++) {
        int child = tree[u].first_child;
        if (child == 0) continue;
        
        int best_child = -1;
        long long best_sum = -1;
        
        while (child != 0) {
            if (tree[child].sum > best_sum || 
                (tree[child].sum == best_sum && child < best_child)) {
                best_child = child;
                best_sum = tree[child].sum;
            }
            child = tree[child].next_sibling;
        }
        tree[best_child].has_path = true;
        next_on_path[best_child] = u;
    }
    
    // 处理独子情况
    for (int u = 1; u <= n; u++) {
        int child = tree[u].first_child;
        if (child == 0) continue;
        
        if (tree[child].next_sibling == 0) {
            tree[child].has_path = true;
            next_on_path[child] = u;
        }
    }
    
    tree[1].has_path = true;
    
    // 优化：预处理每个节点的引路者
    // 按BFS顺序从根节点开始处理
    
    int queue[MAXN];
    int front = 0, rear = 0;
    queue[rear++] = 1;
    
    // 为每个节点预处理师承路径上的第一个更高节点
    while (front < rear) {
        int u = queue[front++];
        
        // 处理子节点
        int child = tree[u].first_child;
        while (child != 0) {
            queue[rear++] = child;
            child = tree[child].next_sibling;
        }
        
        if (u == 1) {
            tree[u].result = -1;
            continue;
        }
        
        if (!tree[u].has_path) {
            tree[u].result = -1;
            continue;
        }
        
        int parent = next_on_path[u];
        
        // 如果父节点内力值更高，直接记录
        if (tree[parent].value > tree[u].value) {
            tree[u].result = parent;
        } else {
            // 否则，沿着父节点的引路者继续查找
            int candidate = tree[parent].result;
            while (candidate != -1) {
                if (tree[candidate].value > tree[u].value) {
                    tree[u].result = candidate;
                    break;
                }
                candidate = tree[candidate].result;
            }
            if (candidate == -1) {
                tree[u].result = -1;
            }
        }
    }
    
    // 输出结果
    for (int i = 1; i <= n; i++) {
        cout << tree[i].result << "\n";
    }
    
    return 0;
}