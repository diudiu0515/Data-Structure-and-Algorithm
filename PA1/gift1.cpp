#include <iostream>
using namespace std;

int n;
long long p;
long long c1[45], c2[45];
long long sum1[1 << 21], sum2[1 << 21];

// 生成所有组合 - 保持原样
void burget(int start, int end, long long currentsum, long long *sums, int &kind) {
    if (start > end) {
        sums[kind] = currentsum;
        kind++;
        return;
    }
    burget(start + 1, end, currentsum + c1[start], sums, kind);
    burget(start + 1, end, currentsum + c2[start], sums, kind);
}

// 优化的快速排序 - 避免最坏情况
void quick_sort(long long *arr, int left, int right) {
    if (left >= right) return;
    
    // 三数取中法选择pivot，避免最坏情况
    int mid = left + (right - left) / 2;
    if (arr[mid] < arr[left]) {
        long long temp = arr[left];
        arr[left] = arr[mid];
        arr[mid] = temp;
    }
    if (arr[right] < arr[left]) {
        long long temp = arr[left];
        arr[left] = arr[right];
        arr[right] = temp;
    }
    if (arr[right] < arr[mid]) {
        long long temp = arr[mid];
        arr[mid] = arr[right];
        arr[right] = temp;
    }
    
    long long pivot = arr[mid];
    int i = left, j = right;
    
    while (i <= j) {
        while (arr[i] < pivot) i++;
        while (arr[j] > pivot) j--;
        if (i <= j) {
            long long temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
            i++;
            j--;
        }
    }
    
    quick_sort(arr, left, j);
    quick_sort(arr, i, right);
}

// 优化的二分查找 - 内联提高速度
inline int binary_search(long long target, long long *arr, int size) {
    int left = 0, right = size - 1;
    int result = -1;
    
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] <= target) {
            result = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return result;
}

int main() {
    scanf("%d %lld", &n, &p);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &c1[i], &c2[i]);
    }
    
    int mid = n / 2;
    int kind1 = 0, kind2 = 0;
    
    // 生成组合
    burget(0, mid - 1, 0, sum1, kind1);
    burget(mid, n - 1, 0, sum2, kind2);
    
    // 只对sum2排序（因为我们要在sum2中二分查找）
    quick_sort(sum2, 0, kind2 - 1);
    
    long long plan = 0;
    
    // 对每个sum1[i]进行二分查找
    for (int i = 0; i < kind1; i++) {
        if (sum1[i] > p) continue;
        
        long long remain = p - sum1[i];
        int pos = binary_search(remain, sum2, kind2);
        
        if (pos != -1) {
            plan += (pos + 1);
        }
    }
    
    printf("%lld\n", plan);
    return 0;
}