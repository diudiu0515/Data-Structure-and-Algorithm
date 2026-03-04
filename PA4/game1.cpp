#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int m,n;
int t[100005];
long long dis[100005];//每个节点记录到它的最短距离
int plan[100005];//每个节点记录到它的最短距离方案数
int visited[100005];//每个节点是否已经确定最短路径

#define INF 1e18
#define MAX 1000000007

struct side{
    int to;//到达的点
    int next;//下一条边
};

side sides[200005];//无向图，每条边存两遍
int head[100005];//当前节点的第一条边在sides中的索引
int count;//添加了多少条边到sides

void initGraph(int n){
    for(int i=1;i<=n;i++){
        head[i]=-1;
    }
    count=0;
}//初始没有边

void addSide(int u,int v){
    //u到v的边
    sides[count].to=v;
    sides[count].next=head[u];//这条边的下一条是u原来的第一条边
    head[u]=count;
    count++;
    //v到u的边
    sides[count].to=u;
    sides[count].next=head[v];//这条边的下一条是u原来的第一条边
    head[v]=count;
    count++;
}

//引入最小堆，完成对最小值的快速查找
struct HeapNode{
    long long dist;
    int node;
};

HeapNode heap[400020];
int size;

void swapNodes(int i,int j){
    HeapNode temp=heap[i];
    heap[i]=heap[j];
    heap[j]=temp;
}

//插入时寻找合适位置
void heapUP(int idx){
    while(idx>1){
        int parent=idx/2;//完全二叉树
        if(heap[idx].dist<heap[parent].dist){
            swapNodes(idx,parent);
            idx=parent;
        }else break;
    }
}

//向下寻找正确位置
void heapDown(int idx){
    while(1){
        int left=idx<<1;
        int right=left+1;
        int smallest=idx;
        if(left<=size && heap[left].dist < heap[smallest].dist)
            smallest=left;
        if(right<=size && heap[right].dist < heap[smallest].dist)
            smallest=right;
        if(smallest!=idx){
            swapNodes(idx,smallest);
            idx=smallest;
        }else break;
    }
}

//弹出堆顶，同时更新
int heapPop(long long *disout,int *nodeout){
    if(size==0) return 0;
    *disout=heap[1].dist;
    *nodeout=heap[1].node;
    heap[1]=heap[size];
    size--;
    if(size>0) heapDown(1);
    return 1;
}

//入堆
void heapPush(long long dist,int node){
    size++;
    heap[size].dist=dist;
    heap[size].node=node;
    heapUP(size);
}

int main(){
    scanf("%d %d",&n,&m);
    for(int i=1;i<=n;i++){
        scanf("%d",&t[i]);
    }
    initGraph(n);
    for(int i=0;i<m;i++){
        int u,v;
        scanf("%d %d",&u,&v);
        addSide(u,v);
    }
    for(int i=1;i<=n;i++){
        dis[i]=INF;
        plan[i]=0;
        visited[i]=0;
    }
    dis[1]=t[1];
    plan[1]=1;
    size=0;
    heapPush(dis[1],1);
    while(1){
        long long cur_dis;
        int u;
        if(!heapPop(&cur_dis,&u)) break;//取最小距离节点
        if(cur_dis>dis[u]) continue;//同一节点可能多次加入堆，但最短的只有一个，所以cur_dis更长的话就不管了
        visited[u]=1;//确定标记最短路径
        if(u==n) break;
        for(int e=head[u];e!=-1;e=sides[e].next){
            int v=sides[e].to;
            if(visited[v]) continue;//如果邻居已确定最短路径就跳过
            long long new_dis=dis[u]+t[v];
            if(new_dis<dis[v]){
                dis[v]=new_dis;
                plan[v]=plan[u];
                heapPush(new_dis,v);
            }else if(new_dis==dis[v]){
                plan[v]=(plan[u]+plan[v])%MAX;
            }
        }
    }
    printf("%lld\n", dis[n]);
    printf("%d\n", plan[n]);
    return 0;
}