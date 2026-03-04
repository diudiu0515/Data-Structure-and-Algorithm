#include <cstdio>
#include <iostream>
using namespace std;

int m,n,k,q;
int a[1000005];//每个点初始值
int p[1000005];//并查集父节点数组
int tmp[1000005];//临时数组，动态扩容时使用

//维护每个连通块中最大的k个元素
class Heap{
public:
    int capacity,size;
    int *val;
    void init(int x);
    void pop();
    void push(int v);
    int top();
};

void Heap::init(int x){
    val=new int[2];
    val[1]=x;
    capacity=size=1;
}

void Heap::pop(){
    swap(val[1],val[size--]);//先交换后减一
    int cur=1;
    while((cur*2)<=size){
        int left=cur*2,right=left+1,next;
        if(right<=size){
            if(val[left]<=val[right]) next=left;
            else next=right;
        }else next=left;
        if(val[cur]>val[next]) swap(val[cur],val[next]);
        else break;
        cur=next;
    }
}

//保证堆中最多只有k个元素
void Heap::push(int v){
    if(size==k){
        if(v>val[1]) pop();
        else return;
    }
    if(size==capacity){//动态扩容
        for(int i=1;i<=size;i++) tmp[i]=val[i];
        delete[] val;
        capacity=capacity*2;
        val=new int[capacity+1];
        for(int i=1;i<=size;i++) val[i]=tmp[i];
    }
    val[++size]=v;
    int cur=size;
    while(cur>1){
        if(val[cur]<val[cur/2]) swap(val[cur],val[cur/2]);
        else break;
        cur=cur/2;
    }
}

int Heap::top(){
    return val[1];
}

Heap h[1000005];

int find(int x){
    return x==p[x] ? x:p[x]=find(p[x]);
}

void join(int x,int y){
    int x1=find(x),y1=find(y);
    if(x1!=y1){
        if(h[x1].size<h[y1].size) swap(x1,y1);
        while(h[y1].size){
            int v=h[y1].top();
            h[y1].pop();
            h[x1].push(v);
        }
        p[y1]=x1;
        delete h[y1].val;
    }
}

int query(int x){
    int p=find(x);
    return h[p].size<k ? -1:h[p].top();//如果堆中元素不足k个，返回-1；否则返回堆顶（第k大）
}

int main(){
    scanf("%d %d %d %d",&n,&m,&k,&q);
    for(int i=1;i<=n;i++){
        scanf("%d",&a[i]);
        p[i]=i;
        h[i].init(a[i]);
    }
    for(int i=1;i<=m;i++){
        int u,v;
        scanf("%d %d",&u,&v);
        join(u,v);
    }
    for(int i=1;i<=q;i++){
        int operation;
        scanf("%d",&operation);
        if(operation==1){
            int u,v;
            scanf("%d %d",&u,&v);
            join(u,v);
        }else if(operation==2){
            int u;
            scanf("%d",&u);
            printf("%d\n",query(u));
        }
    }
    return 0;
}