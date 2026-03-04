#include <iostream>
using namespace std;

// 手动实现二分查找 - 找到第一个 >= target 的位置
int lowerBound(unsigned int arr[], int size, unsigned int target) {
    int left = 0;
    int right = size;
    
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

// 手动实现快速排序
void quickSort(unsigned int arr[], int left, int right) {
    if (left >= right) return;
    
    unsigned int pivot = arr[left + (right - left) / 2];
    int i = left, j = right;
    
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            unsigned int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    
    quickSort(arr, left, j);
    quickSort(arr, i, right);
}

// 手动实现双端队列（用于queap）
class ManualDeque {
private:
    int* data;      // 存储索引
    int front_idx;  // 队首索引
    int back_idx;   // 队尾索引
    int capacity;   // 容量
    
public:
    ManualDeque(int cap) {
        capacity = cap;
        data = new int[capacity];
        front_idx = 0;
        back_idx = -1;
    }
    
    ~ManualDeque() {
        delete[] data;
    }
    
    bool empty() {
        return back_idx < front_idx;
    }
    
    void push_back(int value) {
        data[++back_idx] = value;
    }
    
    void pop_front() {
        front_idx++;
    }
    
    void pop_back() {
        back_idx--;
    }
    
    int front() {
        return data[front_idx];
    }
    
    int back() {
        return data[back_idx];
    }
};

// 模块1：滑动窗口最大值计算（queap思想）
void calculateSlidingWindowMax(unsigned int x[], unsigned int m[], int n, unsigned int d[]) {
    ManualDeque dq(n + 5);  // 分配足够容量
    
    // 第1天特殊处理，窗口为空，最大值为0
    d[1] = 0;
    
    for (int i = 2; i <= n; i++) {
        // 窗口左边界
        int left = i - m[i];
        
        // 移除队首超出窗口的元素
        while (!dq.empty() && dq.front() < left) {
            dq.pop_front();
        }
        
        // 从队尾移除小于等于当前新加入元素 x[i-1] 的元素
        while (!dq.empty() && x[dq.back()] <= x[i - 1]) {
            dq.pop_back();
        }
        
        dq.push_back(i - 1);
        d[i] = x[dq.front()];
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // 读取n
    int n;
    cin >> n;
    
    // 动态分配数组
    unsigned int* x = new unsigned int[n + 1];
    unsigned int* m = new unsigned int[n + 1];
    unsigned int* d = new unsigned int[n + 1];
    unsigned int* sorted_d = new unsigned int[n];
    
    // 读取x
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
    }
    
    // 读取m
    for (int i = 1; i <= n; i++) {
        cin >> m[i];
    }
    
    int T;
    cin >> T;
    
    // 步骤1：用queap思想求出d（滑动窗口最大值）
    calculateSlidingWindowMax(x, m, n, d);
    
    // 步骤2：将d[1..n]复制到sorted_d并排序
    for (int i = 0; i < n; i++) {
        sorted_d[i] = d[i + 1];
    }
    if (n > 0) {
        quickSort(sorted_d, 0, n - 1);
    }
    
    // 步骤3：处理T个查询
    for (int i = 0; i < T; i++) {
        unsigned int p, q;
        cin >> p >> q;
        
        // 使用手动实现的二分查找
        int low_pos = lowerBound(sorted_d, n, p);
        int mid_pos = lowerBound(sorted_d, n, q);
        
        int low_count = low_pos;
        int mid_count = mid_pos - low_pos;
        
        cout << low_count << " " << mid_count << "\n";
    }
    
    // 释放内存
    delete[] x;
    delete[] m;
    delete[] d;
    delete[] sorted_d;
    
    return 0;
}