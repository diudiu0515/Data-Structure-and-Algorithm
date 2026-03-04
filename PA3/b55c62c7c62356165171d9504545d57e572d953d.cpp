#include "feature.h"
#include <stdlib.h>

typedef long long ll;

// 特征信息
typedef struct {
    int id;
    int weight;
    int value;
    ll contribution;
    int abs_weight;
} Feature;

// 按绝对值排序的Treap节点，维护子树贡献和
typedef struct AbsNode {
    int id;
    int abs_weight;
    int priority;
    ll contribution;    // 当前节点的贡献
    ll subtree_sum;     // 子树贡献和
    int size;           // 子树大小
    struct AbsNode *left, *right;
} AbsNode;

// 按权重排序的Treap节点，用于找第k大
typedef struct WeightNode {
    int id;
    int weight;
    int priority;
    int size;
    struct WeightNode *left, *right;
} WeightNode;

// 全局变量
static Feature *features = NULL;
static AbsNode *abs_root = NULL;
static WeightNode *weight_root = NULL;
static int n;

// 工具函数
static int my_abs(int x) { return x < 0 ? -x : x; }

// 更新AbsNode的size和subtree_sum
static void update_abs_node(AbsNode* node) {
    if (!node) return;
    
    node->size = 1;
    node->subtree_sum = node->contribution;
    
    if (node->left) {
        node->size += node->left->size;
        node->subtree_sum += node->left->subtree_sum;
    }
    
    if (node->right) {
        node->size += node->right->size;
        node->subtree_sum += node->right->subtree_sum;
    }
}

// AbsNode Treap操作
static AbsNode* create_abs_node(int id, int abs_weight, ll contribution) {
    AbsNode* node = (AbsNode*)malloc(sizeof(AbsNode));
    node->id = id;
    node->abs_weight = abs_weight;
    node->contribution = contribution;
    node->priority = rand();
    node->size = 1;
    node->subtree_sum = contribution;
    node->left = node->right = NULL;
    return node;
}

static AbsNode* abs_rotate_right(AbsNode* y) {
    AbsNode* x = y->left;
    y->left = x->right;
    x->right = y;
    
    update_abs_node(y);
    update_abs_node(x);
    return x;
}

static AbsNode* abs_rotate_left(AbsNode* x) {
    AbsNode* y = x->right;
    x->right = y->left;
    y->left = x;
    
    update_abs_node(x);
    update_abs_node(y);
    return y;
}

static AbsNode* abs_insert(AbsNode* root, AbsNode* node) {
    if (!root) return node;
    
    // 按绝对值从大到小排序，相同按id从小到大
    if (node->abs_weight > root->abs_weight || 
        (node->abs_weight == root->abs_weight && node->id < root->id)) {
        root->left = abs_insert(root->left, node);
        update_abs_node(root);
        
        if (root->left->priority > root->priority) {
            root = abs_rotate_right(root);
        }
    } else {
        root->right = abs_insert(root->right, node);
        update_abs_node(root);
        
        if (root->right->priority > root->priority) {
            root = abs_rotate_left(root);
        }
    }
    
    return root;
}

static AbsNode* abs_delete(AbsNode* root, int id, int abs_weight) {
    if (!root) return NULL;
    
    if (abs_weight > root->abs_weight || 
        (abs_weight == root->abs_weight && id < root->id)) {
        root->left = abs_delete(root->left, id, abs_weight);
        update_abs_node(root);
    } else if (abs_weight < root->abs_weight || 
               (abs_weight == root->abs_weight && id > root->id)) {
        root->right = abs_delete(root->right, id, abs_weight);
        update_abs_node(root);
    } else {
        // 找到节点
        if (!root->left || !root->right) {
            AbsNode* temp = root->left ? root->left : root->right;
            free(root);
            return temp;
        }
        
        if (root->left->priority > root->right->priority) {
            root = abs_rotate_right(root);
            root->right = abs_delete(root->right, id, abs_weight);
            update_abs_node(root);
        } else {
            root = abs_rotate_left(root);
            root->left = abs_delete(root->left, id, abs_weight);
            update_abs_node(root);
        }
    }
    
    return root;
}

// 查找第k个节点的贡献和（前k个的总和）
static ll abs_query_kth_sum(AbsNode* root, int k) {
    if (!root || k <= 0) return 0;
    
    int left_size = root->left ? root->left->size : 0;
    
    if (k <= left_size) {
        return abs_query_kth_sum(root->left, k);
    } else if (k == left_size + 1) {
        ll left_sum = root->left ? root->left->subtree_sum : 0;
        return left_sum + root->contribution;
    } else {
        ll left_sum = root->left ? root->left->subtree_sum : 0;
        return left_sum + root->contribution + 
               abs_query_kth_sum(root->right, k - left_size - 1);
    }
}

// 更新AbsNode中的贡献值
static AbsNode* abs_update_contribution(AbsNode* root, int id, int abs_weight, ll new_contribution) {
    if (!root) return NULL;
    
    if (abs_weight > root->abs_weight || 
        (abs_weight == root->abs_weight && id < root->id)) {
        root->left = abs_update_contribution(root->left, id, abs_weight, new_contribution);
        update_abs_node(root);
    } else if (abs_weight < root->abs_weight || 
               (abs_weight == root->abs_weight && id > root->id)) {
        root->right = abs_update_contribution(root->right, id, abs_weight, new_contribution);
        update_abs_node(root);
    } else {
        // 找到节点
        root->contribution = new_contribution;
        update_abs_node(root);
    }
    
    return root;
}

// WeightNode Treap操作
static WeightNode* create_weight_node(int id, int weight) {
    WeightNode* node = (WeightNode*)malloc(sizeof(WeightNode));
    node->id = id;
    node->weight = weight;
    node->priority = rand();
    node->size = 1;
    node->left = node->right = NULL;
    return node;
}

static void update_weight_size(WeightNode* node) {
    if (!node) return;
    node->size = 1;
    if (node->left) node->size += node->left->size;
    if (node->right) node->size += node->right->size;
}

static WeightNode* weight_rotate_right(WeightNode* y) {
    WeightNode* x = y->left;
    y->left = x->right;
    x->right = y;
    
    update_weight_size(y);
    update_weight_size(x);
    return x;
}

static WeightNode* weight_rotate_left(WeightNode* x) {
    WeightNode* y = x->right;
    x->right = y->left;
    y->left = x;
    
    update_weight_size(x);
    update_weight_size(y);
    return y;
}

static WeightNode* weight_insert(WeightNode* root, WeightNode* node) {
    if (!root) return node;
    
    // 按权重从大到小排序，相同按id从小到大
    if (node->weight > root->weight || 
        (node->weight == root->weight && node->id < root->id)) {
        root->left = weight_insert(root->left, node);
        update_weight_size(root);
        
        if (root->left->priority > root->priority) {
            root = weight_rotate_right(root);
        }
    } else {
        root->right = weight_insert(root->right, node);
        update_weight_size(root);
        
        if (root->right->priority > root->priority) {
            root = weight_rotate_left(root);
        }
    }
    
    return root;
}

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
        if (!root->left || !root->right) {
            WeightNode* temp = root->left ? root->left : root->right;
            free(root);
            return temp;
        }
        
        if (root->left->priority > root->right->priority) {
            root = weight_rotate_right(root);
            root->right = weight_delete(root->right, id, weight);
            update_weight_size(root);
        } else {
            root = weight_rotate_left(root);
            root->left = weight_delete(root->left, id, weight);
            update_weight_size(root);
        }
    }
    
    return root;
}

static int find_kth_weight(WeightNode* root, int k) {
    while (root) {
        int left_size = root->left ? root->left->size : 0;
        if (k == left_size + 1) {
            return root->id;
        } else if (k <= left_size) {
            root = root->left;
        } else {
            k -= left_size + 1;
            root = root->right;
        }
    }
    return -1;
}

// 接口函数
void init(int _n, const int *w, const int *x) {
    n = _n;
    features = (Feature*)malloc((n + 1) * sizeof(Feature));
    
    // 初始化随机种子
    srand(12345);
    
    // 初始化特征
    for (int i = 1; i <= n; i++) {
        features[i].id = i;
        features[i].weight = w[i];
        features[i].value = x[i];
        features[i].abs_weight = my_abs(w[i]);
        features[i].contribution = (ll)w[i] * x[i];
        
        // 插入到Abs Treap
        AbsNode* abs_node = create_abs_node(i, features[i].abs_weight, features[i].contribution);
        abs_root = abs_insert(abs_root, abs_node);
        
        // 插入到Weight Treap
        WeightNode* weight_node = create_weight_node(i, w[i]);
        weight_root = weight_insert(weight_root, weight_node);
    }
}

void modify_weight(int i, int w) {
    // 从Treap中删除旧的
    int old_abs = features[i].abs_weight;
    int old_weight = features[i].weight;
    
    abs_root = abs_delete(abs_root, i, old_abs);
    weight_root = weight_delete(weight_root, i, old_weight);
    
    // 更新特征
    features[i].weight = w;
    features[i].abs_weight = my_abs(w);
    features[i].contribution = (ll)w * features[i].value;
    
    // 插入新的
    AbsNode* abs_node = create_abs_node(i, features[i].abs_weight, features[i].contribution);
    abs_root = abs_insert(abs_root, abs_node);
    
    WeightNode* weight_node = create_weight_node(i, w);
    weight_root = weight_insert(weight_root, weight_node);
}

void modify_value(int k, int x) {
    // 找到第k大的特征ID
    int id = find_kth_weight(weight_root, k);
    
    // 记录旧的贡献值
    ll old_contribution = features[id].contribution;
    
    // 更新特征
    features[id].value = x;
    features[id].contribution = (ll)features[id].weight * x;
    
    // 更新Abs Treap中的贡献值
    abs_root = abs_update_contribution(abs_root, id, features[id].abs_weight, features[id].contribution);
}

long long calculate(int k) {
    // 查询Abs Treap中前k个节点的贡献和
    return abs_query_kth_sum(abs_root, k);
}