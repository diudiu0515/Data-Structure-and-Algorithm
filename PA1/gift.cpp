#include <iostream>
using namespace std;

int n;
long long p;
long long c1[45],c2[45];
long long sum1[1<<21],sum2[1<<21];

void burget(int start,int end,long long currentsum,long long *sums,int &kind){
    if(start>end){
        sums[kind]=currentsum;
        kind++;
        return;
    }
    burget(start+1,end,currentsum+c1[start],sums,kind);
    burget(start+1,end,currentsum+c2[start],sums,kind);
}

void sort(long long *sums,int left,int right){
    if(left>=right) return;
    int mid=(left+right)/2;
    int i=left,j=right;
    long long medium=sums[mid];
    while (i<=j){
        while(sums[i]<medium) i++;
        while(sums[j]>medium) j--;
        if(i<=j){
            long long temp=sums[j];
            sums[j]=sums[i];
            sums[i]=temp;
            i++;
            j--;
        }
    }
    sort(sums,left,j);
    sort(sums,i,right);
}

int binarysearch(long long *sum,int size,long long target){
    int result=-1;
    int left=0,right=size-1;
    while(left<=right){
        int mid=left+(right-left)/2;
        if(sum[mid]<=target){
            result=mid;
            left=mid+1;
        }
        else right=mid-1;
    }
    return result;
}

int main(){
    scanf("%d %lld",&n,&p);
    for(int i=0;i<n;i++){
        scanf("%lld %lld",&c1[i],&c2[i]);
    }
    int mid=n/2;
    int kind1=0,kind2=0;
    burget(0,mid-1,0,sum1,kind1);
    burget(mid,n-1,0,sum2,kind2);
    sort(sum2,0,kind2-1);
    long long  plans=0;
    for(int i=0;i<kind1;i++){
        if(sum1[i]>p) continue;
        long long plan=binarysearch(sum2,kind2,p-sum1[i]);
        if(plan!=-1) plans+=plan+1;
    }
    printf("%lld",plans);
    return 0;
}
