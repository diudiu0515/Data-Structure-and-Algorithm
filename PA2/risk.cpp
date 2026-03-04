#include <iostream>
using namespace std;

int n;
long long infect[1000005];//确诊人数
long long trace[1000005];//追溯天数
int t;
long long p,q;
long long member[1000005];//每个窗口的确诊最大人数

class deque{
private:
    int data[1000005];
    int front;//表示最早加入的元素位置
    int back;//表示最新加入的元素位置
public:
    deque(){front=0;back=-1;}
    bool empty(){return back<front;}
    int getFront(){return data[front];}
    int getBack(){return data[back];}
    void pushback(long long value){data[++back]=value;}
    void popFront(){front++;}
    void popBack(){back--;}
};

void windowMax(int n){
    deque dq;
    member[0]=0;
    const long long c=1;
    for(int i=1;i<n;i++){
        long long left=i-trace[i];
        if(left<0) left=0;
        while (!dq.empty() && dq.getFront() < left) {
            dq.popFront();//不在窗口
        }
        while (!dq.empty() && infect[dq.getBack()] <= infect[i - 1]) {
            dq.popBack();//小的不能在大的前面
        }
        dq.pushback(i - 1);
        member[i] = !dq.empty() ? infect[dq.getFront()] : 0;
    }
}

//快速排序
void quickSort(long long arr[],int left,int right){
    if(left>=right) return;
    long long mid=arr[(left+right)/2];
    int i=left,j=right;
    while(i<j){
        while(arr[i]<mid) i++;
        while(arr[j]>mid) j--;
        if(i<=j){
            long long temp=arr[i];
            arr[i]=arr[j];
            arr[j]=temp;
            i++;
            j--;
        }
    }
    quickSort(arr,left,j);
    quickSort(arr,i,right);
}

//二分搜索
int BinarySearch(long long arr[],int size,long long target){
    int left=0;
    int right=size;
    while(left<right){
        int mid=(left+right)/2;
        if(arr[mid]<target){
            left=mid+1;
        }
        else right=mid;
    }
    return left;
}

int main(){
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%lld",&infect[i]);
    }
    for(int i=0;i<n;i++){
        scanf("%lld",&trace[i]);
    }
    scanf("%d",&t);
    windowMax(n);
    quickSort(member,0,n-1);
    for(int i=0;i<t;i++){
        scanf("%lld %lld",&p,&q);
        int lowrisk=BinarySearch(member,n,p);
        int highrisk=BinarySearch(member,n,q)-lowrisk;
        printf("%d %d\n",lowrisk,highrisk);
    }
    
}