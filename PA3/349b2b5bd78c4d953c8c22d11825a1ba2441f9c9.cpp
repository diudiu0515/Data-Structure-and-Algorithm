#include <cstdio>
#include <climits>
#include <cstdlib>

using namespace std;

typedef long long LL;

const int MAX_D = 5;
const int MAX_N = 100010;
const int LEAF_SIZE = 16; // 叶子节点存储的最大点数

struct Point {
    int coords[MAX_D];
};

Point points[MAX_N];
int n, d;

// KD树节点
struct KDNode {
    Point min_bound, max_bound; // 节点包含点的边界
    Point *pt_list;            // 叶子节点的点列表
    int pt_cnt;                // 叶子节点的点数
    int split_dim;             // 分割维度
    int split_val;             // 分割值
    KDNode *left, *right;      // 左右子树
    
    KDNode() : pt_list(NULL), pt_cnt(0), left(NULL), right(NULL) {}
};

// 交换两个Point指针
void swap_points(Point** a, Point** b) {
    Point* temp = *a;
    *a = *b;
    *b = temp;
}

// 手动实现快速选择算法，找到第k小的元素
Point* quick_select(Point** pt_ptrs, int left, int right, int k, int split_dim) {
    if (left == right) return pt_ptrs[left];
    
    // 随机选择pivot
    int pivot_index = left + rand() % (right - left + 1);
    Point* pivot = pt_ptrs[pivot_index];
    
    // 将pivot移到末尾
    swap_points(&pt_ptrs[pivot_index], &pt_ptrs[right]);
    
    int store_index = left;
    for (int i = left; i < right; i++) {
        if (pt_ptrs[i]->coords[split_dim] < pivot->coords[split_dim]) {
            swap_points(&pt_ptrs[store_index], &pt_ptrs[i]);
            store_index++;
        }
    }
    
    // 将pivot放回正确位置
    swap_points(&pt_ptrs[store_index], &pt_ptrs[right]);
    
    if (store_index == k) {
        return pt_ptrs[store_index];
    } else if (store_index < k) {
        return quick_select(pt_ptrs, store_index + 1, right, k, split_dim);
    } else {
        return quick_select(pt_ptrs, left, store_index - 1, k, split_dim);
    }
}

// 手动实现nth_element功能
void nth_element_points(Point** pt_ptrs, int left, int right, int mid, int split_dim) {
    if (left >= right) return;
    
    // 使用快速选择找到中位数
    quick_select(pt_ptrs, left, right, mid, split_dim);
    
    // 确保左半部分都小于等于中位数（快速选择已经保证这一点）
    // 我们还需要确保右半部分都大于等于中位数，但这在快速选择中已经基本满足
}

// 计算两点距离的平方
LL dist_sq(const Point& a, const Point& b) {
    LL res = 0;
    for (int i = 0; i < d; i++) {
        LL diff = (LL)a.coords[i] - b.coords[i];
        res += diff * diff;
    }
    return res;
}

// 计算点到边界框的最小可能距离平方
LL min_possible_dist_sq(const Point& query, const Point& min_bound, const Point& max_bound) {
    LL res = 0;
    for (int i = 0; i < d; i++) {
        if (query.coords[i] < min_bound.coords[i]) {
            LL diff = (LL)min_bound.coords[i] - query.coords[i];
            res += diff * diff;
        } else if (query.coords[i] > max_bound.coords[i]) {
            LL diff = (LL)query.coords[i] - max_bound.coords[i];
            res += diff * diff;
        }
    }
    return res;
}

// 构建KD树
KDNode* build_kdtree(Point** pt_ptrs, int cnt, int depth) {
    if (cnt == 0) return NULL;
    
    KDNode* node = new KDNode();
    
    // 如果点数小于等于叶子节点容量，创建叶子节点
    if (cnt <= LEAF_SIZE) {
        node->pt_list = new Point[cnt];
        node->pt_cnt = cnt;
        
        // 初始化边界
        for (int i = 0; i < d; i++) {
            node->min_bound.coords[i] = pt_ptrs[0]->coords[i];
            node->max_bound.coords[i] = pt_ptrs[0]->coords[i];
        }
        
        // 复制点并更新边界
        for (int i = 0; i < cnt; i++) {
            // 复制点
            for (int j = 0; j < d; j++) {
                node->pt_list[i].coords[j] = pt_ptrs[i]->coords[j];
                
                // 更新边界
                if (pt_ptrs[i]->coords[j] < node->min_bound.coords[j])
                    node->min_bound.coords[j] = pt_ptrs[i]->coords[j];
                if (pt_ptrs[i]->coords[j] > node->max_bound.coords[j])
                    node->max_bound.coords[j] = pt_ptrs[i]->coords[j];
            }
        }
        return node;
    }
    
    // 选择分割维度：轮换维度
    node->split_dim = depth % d;
    
    // 找到中位数（手动实现nth_element）
    int mid = cnt / 2;
    nth_element_points(pt_ptrs, 0, cnt - 1, mid, node->split_dim);
    
    node->split_val = pt_ptrs[mid]->coords[node->split_dim];
    
    // 初始化边界
    for (int i = 0; i < d; i++) {
        node->min_bound.coords[i] = pt_ptrs[0]->coords[i];
        node->max_bound.coords[i] = pt_ptrs[0]->coords[i];
    }
    for (int i = 1; i < cnt; i++) {
        for (int j = 0; j < d; j++) {
            if (pt_ptrs[i]->coords[j] < node->min_bound.coords[j])
                node->min_bound.coords[j] = pt_ptrs[i]->coords[j];
            if (pt_ptrs[i]->coords[j] > node->max_bound.coords[j])
                node->max_bound.coords[j] = pt_ptrs[i]->coords[j];
        }
    }
    
    // 递归构建子树
    node->left = build_kdtree(pt_ptrs, mid, depth + 1);
    node->right = build_kdtree(pt_ptrs + mid, cnt - mid, depth + 1);
    
    return node;
}

// 查询最近距离
void query_kdtree(KDNode* node, const Point& query, LL& best_dist) {
    if (!node) return;
    
    // 如果是叶子节点，暴力计算距离
    if (node->pt_cnt > 0) {
        for (int i = 0; i < node->pt_cnt; i++) {
            LL dist = dist_sq(query, node->pt_list[i]);
            if (dist < best_dist) {
                best_dist = dist;
            }
        }
        return;
    }
    
    // 计算当前节点两个子树的可能最小距离
    LL left_dist = LLONG_MAX, right_dist = LLONG_MAX;
    if (node->left) {
        left_dist = min_possible_dist_sq(query, node->left->min_bound, node->left->max_bound);
    }
    if (node->right) {
        right_dist = min_possible_dist_sq(query, node->right->min_bound, node->right->max_bound);
    }
    
    // 先搜索更近的子树
    if (left_dist < right_dist) {
        if (left_dist < best_dist) {
            query_kdtree(node->left, query, best_dist);
        }
        if (right_dist < best_dist) {
            query_kdtree(node->right, query, best_dist);
        }
    } else {
        if (right_dist < best_dist) {
            query_kdtree(node->right, query, best_dist);
        }
        if (left_dist < best_dist) {
            query_kdtree(node->left, query, best_dist);
        }
    }
}

// 释放KD树内存
void delete_kdtree(KDNode* node) {
    if (!node) return;
    if (node->pt_list) {
        delete[] node->pt_list;
    }
    delete_kdtree(node->left);
    delete_kdtree(node->right);
    delete node;
}

int main() {
    // 设置随机种子
    srand(42);
    
    scanf("%d %d", &d, &n);
    
    // 读取所有点
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < d; j++) {
            scanf("%d", &points[i].coords[j]);
        }
    }
    
    // 创建指针数组
    Point* pt_ptrs[MAX_N];
    for (int i = 0; i < n; i++) {
        pt_ptrs[i] = &points[i];
    }
    
    // 构建KD树
    KDNode* root = build_kdtree(pt_ptrs, n, 0);
    
    int q;
    scanf("%d", &q);
    
    Point query;
    for (int i = 0; i < q; i++) {
        for (int j = 0; j < d; j++) {
            scanf("%d", &query.coords[j]);
        }
        
        LL best_dist = LLONG_MAX;
        query_kdtree(root, query, best_dist);
        
        printf("%lld\n", best_dist);
    }
    
    // 清理内存
    delete_kdtree(root);
    
    return 0;
}