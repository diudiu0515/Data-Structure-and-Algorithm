#include "feature.h"
#include <stdlib.h>
#include <stddef.h>

typedef long long ll;

// 特征信息结构
typedef struct Feature {
    int id;            // 特征编号
    int weight;        // 权重
    int value;         // 样本值
    ll contribution;   // 权重 * 值
} Feature;

// Treap节点 - 按绝对值排序
typedef struct AbsNode {
    int id;            // 特征ID
    int abs_weight;    // 权重绝对值
    int priority;      // 优先级（随机值）
    
    struct AbsNode* left;
    struct AbsNode* right;
    struct AbsNode* parent;
} AbsNode;

// Treap节点 - 按权重排序（用于找第k大）
typedef struct WeightNode {
    int id;            // 特征ID
    int weight;        // 权重
    int priority;      // 优先级（随机值）
    int size;          // 子树大小
    
    struct WeightNode* left;
    struct WeightNode* right;
    struct WeightNode* parent;
} WeightNode;

// 全局变量
static Feature* features = NULL;  // 特征数组
static AbsNode* abs_root = NULL;  // 按绝对值排序的Treap根节点
static WeightNode* weight_root = NULL; // 按权重排序的Treap根节点
static int n;                     // 特征总数

// 工具函数：绝对值
static int my_abs(int x) {
    return x < 0 ? -x : x;
}

// 工具函数：交换两个整数
static void swap_int(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Treap辅助函数 - AbsNode
static AbsNode* create_abs_node(int id, int abs_weight) {
    AbsNode* node = (AbsNode*)malloc(sizeof(AbsNode));
    node->id = id;
    node->abs_weight = abs_weight;
    node->priority = rand();
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    return node;
}

static void update_abs_parent(AbsNode* node) {
    if (node->left) node->left->parent = node;
    if (node->right) node->right->parent = node;
}

// 右旋
static AbsNode* abs_right_rotate(AbsNode* y) {
    AbsNode* x = y->left;
    y->left = x->right;
    x->right = y;
    
    if (y->left) y->left->parent = y;
    if (x->right) x->right->parent = x;
    
    return x;
}

// 左旋
static AbsNode* abs_left_rotate(AbsNode* x) {
    AbsNode* y = x->right;
    x->right = y->left;
    y->left = x;
    
    if (x->right) x->right->parent = x;
    if (y->left) y->left->parent = y;
    
    return y;
}

// 插入AbsNode
static AbsNode* abs_insert(AbsNode* root, AbsNode* node) {
    if (!root) {
        node->parent = NULL;
        return node;
    }
    
    // 按绝对值从大到小排序，绝对值相同按id从小到大
    if (node->abs_weight > root->abs_weight || 
        (node->abs_weight == root->abs_weight && node->id < root->id)) {
        root->left = abs_insert(root->left, node);
        root->left->parent = root;
        
        if (root->left->priority > root->priority) {
            root = abs_right_rotate(root);
        }
    } else {
        root->right = abs_insert(root->right, node);
        root->right->parent = root;
        
        if (root->right->priority > root->priority) {
            root = abs_left_rotate(root);
        }
    }
    
    return root;
}

// 删除AbsNode
static AbsNode* abs_delete(AbsNode* root, int id, int abs_weight) {
    if (!root) return NULL;
    
    if (abs_weight > root->abs_weight || 
        (abs_weight == root->abs_weight && id < root->id)) {
        root->left = abs_delete(root->left, id, abs_weight);
        if (root->left) root->left->parent = root;
    } else if (abs_weight < root->abs_weight || 
               (abs_weight == root->abs_weight && id > root->id)) {
        root->right = abs_delete(root->right, id, abs_weight);
        if (root->right) root->right->parent = root;
    } else {
        // 找到要删除的节点
        if (!root->left || !root->right) {
            AbsNode* temp = root->left ? root->left : root->right;
            free(root);
            if (temp) temp->parent = root->parent;
            return temp;
        }
        
        if (root->left->priority > root->right->priority) {
            root = abs_right_rotate(root);
            root->right = abs_delete(root->right, id, abs_weight);
            if (root->right) root->right->parent = root;
        } else {
            root = abs_left_rotate(root);
            root->left = abs_delete(root->left, id, abs_weight);
            if (root->left) root->left->parent = root;
        }
    }
    
    return root;
}

// Treap辅助函数 - WeightNode
static WeightNode* create_weight_node(int id, int weight) {
    WeightNode* node = (WeightNode*)malloc(sizeof(WeightNode));
    node->id = id;
    node->weight = weight;
    node->priority = rand();
    node->size = 1;
    node->left = NULL;
    node->right = NULL;
    node->parent = NULL;
    return node;
}

static void update_weight_size(WeightNode* node) {
    if (!node) return;
    node->size = 1;
    if (node->left) {
        node->size += node->left->size;
        node->left->parent = node;
    }
    if (node->right) {
        node->size += node->right->size;
        node->right->parent = node;
    }
}

// 右旋
static WeightNode* weight_right_rotate(WeightNode* y) {
    WeightNode* x = y->left;
    y->left = x->right;
    x->right = y;
    
    update_weight_size(y);
    update_weight_size(x);
    
    return x;
}

// 左旋
static WeightNode* weight_left_rotate(WeightNode* x) {
    WeightNode* y = x->right;
    x->right = y->left;
    y->left = x;
    
    update_weight_size(x);
    update_weight_size(y);
    
    return y;
}

// 插入WeightNode
static WeightNode* weight_insert(WeightNode* root, WeightNode* node) {
    if (!root) {
        node->parent = NULL;
        node->size = 1;
        return node;
    }
    
    // 按权重从大到小排序，权重相同按id从小到大
    if (node->weight > root->weight || 
        (node->weight == root->weight && node->id < root->id)) {
        root->left = weight_insert(root->left, node);
        update_weight_size(root);
        
        if (root->left->priority > root->priority) {
            root = weight_right_rotate(root);
        }
    } else {
        root->right = weight_insert(root->right, node);
        update_weight_size(root);
        
        if (root->right->priority > root->priority) {
            root = weight_left_rotate(root);
        }
    }
    
    return root;
}

// 删除WeightNode
static WeightNode* weight_delete(WeightNode* root, int id, int weight) {
    if (!root) return NULL;
    
    if (weight > root->weight || 
        (weight == root->weight && id < root->id)) {
        root->left = weight_delete(root->left, id, weight);
        update_weight_size(root);
    } else if (weight < root->weight || 
               (weight == root->weight && id > root->id)) {
        root->right = weight_delete(root->right, id, weight);
        update_weight_size(root);
    } else {
        // 找到要删除的节点
        if (!root->left || !root->right) {
            WeightNode* temp = root->left ? root->left : root->right;
            free(root);
            return temp;
        }
        
        if (root->left->priority > root->right->priority) {
            root = weight_right_rotate(root);
            root->right = weight_delete(root->right, id, weight);
            update_weight_size(root);
        } else {
            root = weight_left_rotate(root);
            root->left = weight_delete(root->left, id, weight);
            update_weight_size(root);
        }
    }
    
    return root;
}

// 查找第k大的特征ID（按权重从大到小）
static int find_kth_largest(WeightNode* root, int k) {
    WeightNode* curr = root;
    
    while (curr) {
        int left_size = curr->left ? curr->left->size : 0;
        
        if (k == left_size + 1) {
            return curr->id;
        } else if (k <= left_size) {
            curr = curr->left;
        } else {
            k -= left_size + 1;
            curr = curr->right;
        }
    }
    
    return -1; // 不应该发生
}

// 初始化函数
void init(int _n, const int *w, const int *x) {
    n = _n;
    
    // 分配特征数组
    features = (Feature*)malloc((n + 1) * sizeof(Feature));
    
    // 初始化随机种子
    srand(12345);
    
    // 初始化特征并插入Treap
    for (int i = 1; i <= n; i++) {
        features[i].id = i;
        features[i].weight = w[i];
        features[i].value = x[i];
        features[i].contribution = (ll)w[i] * x[i];
        
        // 插入到绝对值Treap
        AbsNode* abs_node = create_abs_node(i, my_abs(w[i]));
        abs_root = abs_insert(abs_root, abs_node);
        
        // 插入到权重Treap
        WeightNode* weight_node = create_weight_node(i, w[i]);
        weight_root = weight_insert(weight_root, weight_node);
    }
}

// 修改权重
void modify_weight(int i, int w) {
    // 从绝对值Treap中删除旧的
    int old_abs_weight = my_abs(features[i].weight);
    abs_root = abs_delete(abs_root, i, old_abs_weight);
    
    // 从权重Treap中删除旧的
    int old_weight = features[i].weight;
    weight_root = weight_delete(weight_root, i, old_weight);
    
    // 更新特征信息
    features[i].weight = w;
    features[i].contribution = (ll)w * features[i].value;
    
    // 插入到绝对值Treap
    AbsNode* abs_node = create_abs_node(i, my_abs(w));
    abs_root = abs_insert(abs_root, abs_node);
    
    // 插入到权重Treap
    WeightNode* weight_node = create_weight_node(i, w);
    weight_root = weight_insert(weight_root, weight_node);
}

// 修改值
void modify_value(int k, int x) {
    // 找到第k大的特征ID
    int id = find_kth_largest(weight_root, k);
    
    // 从绝对值Treap中删除旧的
    int old_abs_weight = my_abs(features[id].weight);
    abs_root = abs_delete(abs_root, id, old_abs_weight);
    
    // 更新特征值
    features[id].value = x;
    features[id].contribution = (ll)features[id].weight * x;
    
    // 重新插入到绝对值Treap
    AbsNode* abs_node = create_abs_node(id, old_abs_weight); // 绝对值没变
    abs_root = abs_insert(abs_root, abs_node);
}

// 计算前k个绝对值最大的特征的加权和
long long calculate(int k) {
    ll result = 0;
    
    // 中序遍历绝对值Treap的前k个节点
    // 使用栈进行迭代中序遍历
    AbsNode* stack[100];
    int top = -1;
    AbsNode* curr = abs_root;
    int count = 0;
    
    while (curr != NULL || top >= 0) {
        // 遍历到最左节点
        while (curr != NULL) {
            if (top + 1 < 100) {
                stack[++top] = curr;
            }
            curr = curr->left;
        }
        
        // 弹出节点
        if (top >= 0) {
            curr = stack[top--];
            
            // 处理当前节点
            result += features[curr->id].contribution;
            count++;
            
            if (count >= k) break;
            
            // 转向右子树
            curr = curr->right;
        }
    }
    
    return result;
}