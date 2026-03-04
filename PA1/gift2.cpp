#include <cstdio>

int n;
long long P;
long long c1[45], c2[45];

// 全局数组存储结果，2^20 = 1048576
long long leftSums[1 << 20];
long long rightSums[1 << 20];
int leftSize = 0, rightSize = 0;

// 生成从 start 到 end 的所有可能选择的总花费
void dfs(int start, int end, long long sum, long long sums[], int& size) {
    if (start > end) {
        sums[size++] = sum;
        return;
    }
    dfs(start + 1, end, sum + c1[start], sums, size);
    dfs(start + 1, end, sum + c2[start], sums, size);
}

// 快速排序实现
void quickSort(long long arr[], int left, int right) {
    if (left >= right) return;
    
    long long pivot = arr[(left + right) / 2];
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
    
    quickSort(arr, left, j);
    quickSort(arr, i, right);
}

// 二分查找：找到第一个 > target 的位置
int upperBound(long long arr[], int size, long long target) {
    int left = 0, right = size;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] <= target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

int main() {
    scanf("%d %lld", &n, &P);
    
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld", &c1[i], &c2[i]);
    }
    
    int mid = n / 2;
    
    // 生成前半部分的所有方案总花费
    dfs(0, mid - 1, 0, leftSums, leftSize);
    // 生成后半部分的所有方案总花费  
    dfs(mid, n - 1, 0, rightSums, rightSize);
    
    // 对右半部分排序
    quickSort(rightSums, 0, rightSize - 1);
    
    long long ans = 0;
    for (int i = 0; i < leftSize; i++) {
        long long x = leftSums[i];
        if (x > P) continue;
        long long remain = P - x;
        // 在右半部分中查找
        int pos = upperBound(rightSums, rightSize, remain);
        ans += pos;
    }
    
    printf("%lld\n", ans);
    
    return 0;
}