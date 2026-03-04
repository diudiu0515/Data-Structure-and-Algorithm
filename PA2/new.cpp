#include <iostream>
using namespace std;

const int MAXN = 1000010;

// 全局静态数组，不在栈上分配
unsigned int x[MAXN], m[MAXN], d[MAXN], sorted_d[MAXN];

// 手动实现二分查找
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

// 手动实现快速排序（迭代版本）
void quickSort(unsigned int arr[], int left, int right) {
    static int stack[MAXN];
    int top = -1;
    stack[++top] = left;
    stack[++top] = right;
    
    while (top >= 0) {
        right = stack[top--];
        left = stack[top--];
        
        if (left >= right) continue;
        
        unsigned int pivot = arr[(left + right) / 2];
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
        
        if (left < j) {
            stack[++top] = left;
            stack[++top] = j;
        }
        if (i < right) {
            stack[++top] = i;
            stack[++top] = right;
        }
    }
}

// 手动实现双端队列
class ManualDeque {
private:
    int data[MAXN];
    int front_idx;
    int back_idx;
    
public:
    ManualDeque() {
        front_idx = 0;
        back_idx = -1;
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

// 滑动窗口最大值计算
void calculateSlidingWindowMax(int n) {
    ManualDeque dq;
    
    d[1] = 0;
    
    for (int i = 2; i <= n; i++) {
        // 处理边界：确保left不小于1
        long long left = i - (long long)m[i];
        if (left < 1) left = 1;
        
        while (!dq.empty() && dq.front() < left) {
            dq.pop_front();
        }
        
        while (!dq.empty() && x[dq.back()] <= x[i - 1]) {
            dq.pop_back();
        }
        
        dq.push_back(i - 1);
        d[i] = !dq.empty() ? x[dq.front()] : 0;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    
    for (int i = 1; i <= n; i++) {
        cin >> x[i];
    }
    
    for (int i = 1; i <= n; i++) {
        cin >> m[i];
    }
    
    int T;
    cin >> T;
    
    calculateSlidingWindowMax(n);
    
    for (int i = 0; i < n; i++) {
        sorted_d[i] = d[i + 1];
    }
    
    if (n > 0) {
        quickSort(sorted_d, 0, n - 1);
    }
    
    for (int i = 0; i < T; i++) {
        unsigned int p, q;
        cin >> p >> q;
        
        int low_pos = lowerBound(sorted_d, n, p);
        int mid_pos = lowerBound(sorted_d, n, q);
        
        int low_count = low_pos;
        int mid_count = mid_pos - low_pos;
        
        cout << low_count << " " << mid_count << "\n";
    }
    
    return 0;
}