#include <cstdio>
#include <cstdlib>

const int MAXN = 500010;

struct Node {
    int val;  // 舞者代号
    int id;   // 当前编号
    int size;
    bool rev;
    Node *ch[2], *fa;
    
    void init(int v, int i) {
        val = v;
        id = i;
        size = 1;
        rev = false;
        ch[0] = ch[1] = fa = 0;
    }
};

Node pool[MAXN];
int pool_idx = 0;
Node* node_by_id[MAXN];  // 编号到节点的映射

Node* new_node(int val, int id) {
    Node* node = &pool[pool_idx];
    node->init(val, id);
    node_by_id[id] = node;
    pool_idx++;
    return node;
}

class SplayTree {
private:
    Node *root;
    int total;      // 总人数
    int rot_offset; // 旋转偏移量
    
    void push_up(Node *x) {
        if (!x) return;
        x->size = 1;
        if (x->ch[0]) x->size += x->ch[0]->size;
        if (x->ch[1]) x->size += x->ch[1]->size;
    }
    
    void push_down(Node *x) {
        if (!x || !x->rev) return;
        
        Node *tmp = x->ch[0];
        x->ch[0] = x->ch[1];
        x->ch[1] = tmp;
        
        if (x->ch[0]) x->ch[0]->rev ^= 1;
        if (x->ch[1]) x->ch[1]->rev ^= 1;
        
        x->rev = false;
    }
    
    void rotate(Node *x) {
        Node *f = x->fa;
        if (!f) return;
        
        push_down(f);
        push_down(x);
        
        int d = (f->ch[1] == x);
        
        f->ch[d] = x->ch[d^1];
        if (x->ch[d^1]) x->ch[d^1]->fa = f;
        
        x->ch[d^1] = f;
        x->fa = f->fa;
        
        if (f->fa) {
            if (f->fa->ch[0] == f) f->fa->ch[0] = x;
            else f->fa->ch[1] = x;
        }
        f->fa = x;
        
        push_up(f);
        push_up(x);
    }
    
    void splay(Node *x, Node *goal = 0) {
        if (!x) return;
        
        while (x->fa != goal) {
            Node *f = x->fa;
            Node *g = f->fa;
            if (g != goal) {
                if ((f->ch[1] == x) == (g->ch[1] == f)) rotate(f);
                else rotate(x);
            }
            rotate(x);
        }
        
        if (!goal) root = x;
    }
    
    Node* kth(int k) {
        if (k < 1 || k > total) return 0;
        
        Node *x = root;
        while (x) {
            push_down(x);
            int left = x->ch[0] ? x->ch[0]->size : 0;
            
            if (k <= left) {
                x = x->ch[0];
            } else if (k == left + 1) {
                return x;
            } else {
                k -= left + 1;
                x = x->ch[1];
            }
        }
        return 0;
    }
    
    // 根据实际编号获取节点
    Node* get_node_by_real_id(int real_id) {
        // 实际编号 = (原始编号 + rot_offset) % total
        // 但我们需要反向映射
        int original_id = (real_id - rot_offset) % total;
        if (original_id < 0) original_id += total;
        return node_by_id[original_id];
    }
    
    // 在位置pos插入节点（1-based）
    void insert_at(int pos, Node *node) {
        if (total == 0) {
            root = node;
            total = 1;
            return;
        }
        
        if (pos == 1) {
            Node *first = kth(1);
            splay(first);
            node->ch[1] = root;
            root->fa = node;
            root = node;
        } else if (pos == total + 1) {
            Node *last = kth(total);
            splay(last);
            root->ch[1] = node;
            node->fa = root;
        } else {
            Node *curr = kth(pos);
            splay(curr);
            
            Node *left = root->ch[0];
            if (left) {
                left->fa = 0;
                root->ch[0] = 0;
                push_up(root);
                
                node->ch[0] = left;
                left->fa = node;
            }
            
            node->ch[1] = root;
            root->fa = node;
            root = node;
        }
        
        push_up(root);
        total++;
    }

public:
    SplayTree() : root(0), total(0), rot_offset(0) {}
    
    void insert(int x, int p) {
        // 创建新节点，初始编号为p
        Node *node = new_node(x, p);
        
        if (total == 0) {
            root = node;
            total = 1;
            // 如果p=0，所有编号加1，但只有一个人，所以不需要调整
            return;
        }
        
        // 调整现有节点的编号
        if (p == 0) {
            // 所有原舞者编号加1
            for (int i = 0; i < total; i++) {
                Node *nd = node_by_id[i];
                if (nd) nd->id++;
                node_by_id[i+1] = nd;
            }
            node_by_id[0] = node;
            
            // 插入到最前面
            insert_at(1, node);
        } else if (p == total) {
            // 编号不变
            node_by_id[p] = node;
            
            // 插入到最后面
            insert_at(total + 1, node);
        } else {
            // p到n-1号编号加1
            for (int i = total-1; i >= p; i--) {
                Node *nd = node_by_id[i];
                if (nd) {
                    nd->id++;
                    node_by_id[i+1] = nd;
                }
            }
            node_by_id[p] = node;
            
            // 插入到位置p+1（因为位置从1开始）
            insert_at(p + 1, node);
        }
    }
    
    void swap_pos(int i, int j) {
        if (i == j) return;
        
        Node *node_i = get_node_by_real_id(i);
        Node *node_j = get_node_by_real_id(j);
        
        // 交换代号
        int temp = node_i->val;
        node_i->val = node_j->val;
        node_j->val = temp;
    }
    
    void rotate_circle(int r) {
        if (total == 0) return;
        
        rot_offset = (rot_offset + r) % total;
        if (rot_offset < 0) rot_offset += total;
    }
    
    void reverse_interval(int l, int r) {
        if (l >= r) return;
        
        if (l == 1 && r == total) {
            if (root) root->rev ^= 1;
            return;
        }
        
        if (l == 1) {
            Node *right = kth(r + 1);
            splay(right);
            if (root->ch[0]) root->ch[0]->rev ^= 1;
            return;
        }
        
        if (r == total) {
            Node *left = kth(l - 1);
            splay(left);
            if (root->ch[1]) root->ch[1]->rev ^= 1;
            return;
        }
        
        Node *left = kth(l - 1);
        Node *right = kth(r + 1);
        splay(left);
        splay(right, left);
        
        if (root->ch[1]->ch[0]) {
            root->ch[1]->ch[0]->rev ^= 1;
        }
    }
    
    void reverse(int i, int j) {
        if (total <= 1) return;
        
        // 获取实际位置
        Node *node_i = get_node_by_real_id(i);
        Node *node_j = get_node_by_real_id(j);
        
        splay(node_i);
        int pos_i = node_i->ch[0] ? node_i->ch[0]->size + 1 : 1;
        
        splay(node_j);
        int pos_j = node_j->ch[0] ? node_j->ch[0]->size + 1 : 1;
        
        if (pos_i == pos_j) return;
        
        if (pos_i > pos_j) {
            int temp = pos_i;
            pos_i = pos_j;
            pos_j = temp;
        }
        
        // 检查是否是循环区间
        int len = (j - i + total) % total + 1;
        if (len == total) {
            // 整个序列翻转
            if (root) root->rev ^= 1;
            return;
        }
        
        if (pos_i <= pos_j) {
            // 普通区间
            reverse_interval(pos_i, pos_j);
        } else {
            // 循环区间
            reverse_interval(pos_i, total);
            reverse_interval(1, pos_j);
        }
    }
    
    void inorder(Node *x, int *arr, int &idx) {
        if (!x) return;
        push_down(x);
        inorder(x->ch[0], arr, idx);
        arr[idx++] = x->val;
        inorder(x->ch[1], arr, idx);
    }
    
    void output() {
        if (total == 0) {
            printf("\n");
            return;
        }
        
        // 获取中序遍历结果（物理顺序）
        int *arr = new int[total];
        int idx = 0;
        inorder(root, arr, idx);
        
        // 按照编号顺序输出
        // 我们需要知道每个位置对应的编号
        // 先获取每个位置的节点
        Node **nodes = new Node*[total];
        idx = 0;
        
        // 中序遍历获取节点顺序
        Node *stack[MAXN];
        int top = 0;
        Node *cur = root;
        
        while (top > 0 || cur) {
            while (cur) {
                push_down(cur);
                stack[top++] = cur;
                cur = cur->ch[0];
            }
            
            cur = stack[--top];
            nodes[idx++] = cur;
            cur = cur->ch[1];
        }
        
        // 按照编号顺序输出
        for (int i = 0; i < total; i++) {
            // 找到编号为i的节点
            Node *node = get_node_by_real_id(i);
            printf("%d", node->val);
            if (i < total - 1) printf(" ");
        }
        printf("\n");
        
        delete[] arr;
        delete[] nodes;
    }
};

int main() {
    int N, M;
    scanf("%d %d", &N, &M);
    
    SplayTree tree;
    char op[5];
    
    for (int k = 0; k < M; k++) {
        scanf("%s", op);
        
        if (op[0] == 'I') {
            int x, p;
            scanf("%d %d", &x, &p);
            tree.insert(x, p);
        } else if (op[0] == 'S') {
            int i, j;
            scanf("%d %d", &i, &j);
            tree.swap_pos(i, j);
        } else if (op[0] == 'R') {
            int r;
            scanf("%d", &r);
            tree.rotate_circle(r);
        } else if (op[0] == 'F') {
            int i, j;
            scanf("%d %d", &i, &j);
            tree.reverse(i, j);
        }
    }
    
    tree.output();
    
    return 0;
}