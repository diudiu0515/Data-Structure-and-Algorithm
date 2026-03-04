#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

typedef long long LL;

// 使用 const 代替 define
const int MAX_M = 200010;
const int MAX_COORDS = MAX_M * 4 + 10;  // 每个操作最多4个坐标

// 使用枚举代替 define
enum OperationType {
    OP_H = 0,
    OP_Q = 1
};

struct BIT {
    LL tree[MAX_COORDS];
    int size;
};

// 全局数组
int coords[MAX_COORDS];
int sortedCoords[MAX_COORDS];
int coordCnt = 0;

struct Operation {
    OperationType type;  // 使用枚举类型
    int l, r;
    LL* ans;
    int idxL;
    int idxR;
    int idxL1;
};

Operation ops[MAX_M];
LL answers[MAX_M];
int queryCnt = 0;

BIT bit1, bit2;

// 树状数组函数
int lowbit(int x) { return x & -x; }

void bit_init(BIT* bit, int size) {
    bit->size = size;
    memset(bit->tree, 0, sizeof(LL) * (size + 2));
}

void bit_update(BIT* bit, int idx, LL val) {
    while (idx <= bit->size) {
        bit->tree[idx] += val;
        idx += lowbit(idx);
    }
}

LL bit_query(BIT* bit, int idx) {
    LL sum = 0;
    while (idx > 0) {
        sum += bit->tree[idx];
        idx -= lowbit(idx);
    }
    return sum;
}

// 快速排序比较函数
int cmp(const void* a, const void* b) {
    return *(int*)a - *(int*)b;
}

// 二分查找（已排序数组）
int binary_search(int x) {
    int left = 1, right = coordCnt;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (sortedCoords[mid] == x) return mid;
        else if (sortedCoords[mid] < x) left = mid + 1;
        else right = mid - 1;
    }
    return 0;
}

int main() {
    int n, m;
    scanf("%d %d", &n, &m);
    
    // 阶段1：读取所有操作并收集坐标
    coordCnt = 0;
    for (int i = 0; i < m; i++) {
        char op[5];
        int s, t;
        scanf("%s %d %d", op, &s, &t);
        
        if (op[0] == 'H') {
            ops[i].type = OP_H;
        } else {
            ops[i].type = OP_Q;
            ops[i].ans = &answers[queryCnt++];
        }
        ops[i].l = s;
        ops[i].r = t;
        
        // 收集坐标
        coords[coordCnt++] = s;
        coords[coordCnt++] = t;
        if (s > 1) coords[coordCnt++] = s - 1;
        if (t < n) coords[coordCnt++] = t + 1;
    }
    
    // 阶段2：离散化（快速排序 + 去重）
    // 复制并排序
    memcpy(sortedCoords, coords, sizeof(int) * coordCnt);
    qsort(sortedCoords, coordCnt, sizeof(int), cmp);
    
    // 去重
    int uniqueCnt = 1;
    for (int i = 1; i < coordCnt; i++) {
        if (sortedCoords[i] != sortedCoords[uniqueCnt - 1]) {
            sortedCoords[uniqueCnt++] = sortedCoords[i];
        }
    }
    coordCnt = uniqueCnt;
    
    // 修正：确保sortedCoords从1开始
    for (int i = coordCnt; i >= 1; i--) {
        sortedCoords[i] = sortedCoords[i - 1];
    }
    
    // 阶段3：预计算每个操作的离散化索引
    for (int i = 0; i < m; i++) {
        ops[i].idxL = binary_search(ops[i].l);
        ops[i].idxR = binary_search(ops[i].r);
        if (ops[i].type == OP_Q && ops[i].l > 1) {
            ops[i].idxL1 = binary_search(ops[i].l - 1);
        } else {
            ops[i].idxL1 = 0;
        }
    }
    
    // 阶段4：初始化树状数组并处理操作
    bit_init(&bit1, coordCnt);
    bit_init(&bit2, coordCnt);
    
    for (int i = 0; i < m; i++) {
        int idxL = ops[i].idxL;
        int idxR = ops[i].idxR;
        int l = ops[i].l;
        int r = ops[i].r;
        
        if (ops[i].type == OP_H) {
            // 区间加1
            bit_update(&bit1, idxL, 1);
            bit_update(&bit1, idxR + 1, -1);
            bit_update(&bit2, idxL, (LL)(l - 1));
            bit_update(&bit2, idxR + 1, (LL)(-r));
        } else {
            // 区间查询
            LL sumR = bit_query(&bit1, idxR) * (LL)r - bit_query(&bit2, idxR);
            LL sumL = (ops[i].idxL1 > 0) ? 
                     bit_query(&bit1, ops[i].idxL1) * (LL)(l - 1) - bit_query(&bit2, ops[i].idxL1) : 0;
            *(ops[i].ans) = sumR - sumL;
        }
    }
    
    // 阶段5：输出结果
    for (int i = 0; i < queryCnt; i++) {
        printf("%lld\n", answers[i]);
    }
    
    return 0;
}