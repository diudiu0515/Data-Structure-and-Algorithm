#include <cstdio>
#include <cstdlib>
#include <cstring>

int n,m;

struct Poker{
    long long tree[1000000];
    int size;
};

int node[1000000];//类似临时记录本，每一次查询记住查询的左右边界和需要看的两端点
int sortedNode[1000000];
int nodeCount=0;
Poker tree1,tree2;
//共同维护信息，tree1维护d[i]前缀和，tree2维护(i-1)*d[i]的前缀和，
//sum(l,r)= S(r)-S(l-1)；S(x)=x*A(x)-B(x)，A(x)=Σd(i),B(x)=Σ(i-1)*d(i)

struct Operation {
    bool turn;//H为0，Q为1，想不到两种状态的好办法了
    int l, r;//初始左右边界
    long long* ans;
    int idxL;//l离散化后的索引
    int idxR;//r离散化后的索引
    int idxL1;//l-1离散化后的索引
};

Operation operations[200010];
long long answers[200010];// 存储所有查询结果
int query=0;

//使用了树状数组，每个位置管理一个长为lowbit（i）的区间
int lowbit(int x){
    return x&-x; 
}

void initTree(Poker* t,int size){
    t->size=size;
    memset(t->tree,0,sizeof(long long)*(size+2));
}

void updateTree(Poker* t,int idx,long long val){
    while(idx<=t->size){
        t->tree[idx]+=val;//更新这个组
        idx+=lowbit(idx);//跳到下一个包含这个位置的组
    }
}
//update向上跳，query向下加
long long queryTree(Poker* t,int idx){
    long long sum=0;
    while(idx>0){
        sum+=t->tree[idx];
        idx-=lowbit(idx);
    }
    return sum;
}

int cmp(const void* a, const void* b) {
    return *(int*)a-*(int*)b;
}

int binarysearch(int arr[],int size,int target){
    int result=-1;
    int left=1,right=size;//离散化后从1开始
    while(left<=right){
        int mid=left+(right-left)/2;
        if(arr[mid]==target){
            return mid;
        }else if(arr[mid]<target){
            left=mid+1;
        }else{
            right=mid-1;
        }
    }
    return 0;//表示未找到
}

//离散化映射，这样每个操作都有了新编号
void discreted(int arr[]){
    for(int i=0;i<m;i++){
        operations[i].idxL=binarysearch(arr,nodeCount,operations[i].l);
        operations[i].idxR=binarysearch(arr,nodeCount,operations[i].r);
        if(operations[i].turn==1 && operations[i].l>1){//Q指令需要r和l-1
            operations[i].idxL1=binarysearch(arr,nodeCount,operations[i].l-1);
        }else{//H指令只需要l和r+1，不需要找l-1
            operations[i].idxL1=0;
        }
    }
}

//对扑克的翻转or查询操作
void pokerOperate(){
    for(int i=0;i<m;i++){
        int idxL=operations[i].idxL;
        int idxR=operations[i].idxR;
        int l=operations[i].l;
        int r=operations[i].r;
        if(operations[i].turn==0){//H指令
            updateTree(&tree1,idxL,1);//从l开始都加一
            updateTree(&tree1,idxR+1,-1);//从r+1开始都减一
            updateTree(&tree2,idxL,l-1);//加权差分
            updateTree(&tree2,idxR+1,-r);
        }else{//Q指令
            long long sumR=queryTree(&tree1,idxR)*r-queryTree(&tree2,idxR);//sumR=S(r)
            long long sumL=(operations[i].idxL1>0)?queryTree(&tree1,operations[i].idxL1)*(l-1)-queryTree(&tree2,operations[i].idxL1):0;//sumL=S(l-1)
            *(operations[i].ans)=sumR-sumL;
        }//sum(l,r)= S(r)-S(l-1)；S(x)=x*A(x)-B(x)，A(x)=Σd(i),B(x)=Σ(i-1)*d(i)
    }
}

int main(){
    scanf("%d %d",&n,&m);
    nodeCount=0;
    for(int i=0;i<m;i++){
        char operate;
        int s,t;
        scanf("%s %d %d",&operate,&s,&t);
        if(operate=='H'){
            operations[i].turn=0; //H为0
        }else{
            operations[i].turn=1; //Q为1
            operations[i].ans=&answers[query++];//用指针连接，后续可以直接写入
        }
        operations[i].l=s;
        operations[i].r=t;//初始左右边界
        node[nodeCount++]=s;
        node[nodeCount++]=t;
        if(s>1) node[nodeCount++]=s-1;
        if(t<n) node[nodeCount++]=t+1;//记住四个坐标即需要离散化的点
    }
    memcpy(sortedNode,node,sizeof(int)*nodeCount);
    qsort(sortedNode,nodeCount, sizeof(int), cmp);
    int uniqueCount=1;
    for(int i=1;i<nodeCount;i++){
        if(sortedNode[i]!=sortedNode[uniqueCount-1]){
            sortedNode[uniqueCount]=sortedNode[i];
            uniqueCount++;
        }
    }//去重，方便二分查找
    nodeCount=uniqueCount;  
    for(int i=nodeCount;i>=1;i--){
        sortedNode[i]=sortedNode[i - 1];
    }//树状数组索引一般从1开始，后面用lowbit划分长度比较方便
    discreted(sortedNode);
    initTree(&tree1,nodeCount);
    initTree(&tree2,nodeCount);
    pokerOperate();
    for(int i=0;i<query;i++){
        printf("%lld\n",answers[i]);
    }
    return 0;
}