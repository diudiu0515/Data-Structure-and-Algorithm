#include <iostream>
using namespace std;

int n;
int next_on_path[1000005];

struct sectMember{
    int value;
    int master;
    int first_apprentice;
    int next_apprentice;
    int result;
    bool has_path;//是否在师承路上
    long long sum;
} tree[1000005];

//计算子树和
void compute_subtree_sums(){
    int stack[1000005],order[1000055];
    int top=-1,order_index=0;
    stack[++top] = 1;
    while(top>=0){
        int u=stack[top--];
        order[order_index++]=u;
        int child=tree[u].first_apprentice;
        while(child!=0){
            stack[++top] = child;
            child = tree[child].next_apprentice;
        }
    }
    for (int i=order_index-1;i>=0;i--){
        int u=order[i];
        tree[u].sum=tree[u].value;
        int child=tree[u].first_apprentice;
        while(child!=0){
            tree[u].sum+=tree[child].sum;
            child=tree[child].next_apprentice;
        }
    }
}

// 确定正统弟子
void determine_orthodox_disciples(){
    for(int u=1;u<=n;u++){
        int child=tree[u].first_apprentice;
        if(child==0) continue;
        int best_child=-1;
        long long best_sum=-1;
        while(child!=0){
            if (tree[child].sum>best_sum|| (tree[child].sum == best_sum && child < best_child)){
                best_child=child;
                best_sum=tree[child].sum;
            }
            child=tree[child].next_apprentice;
        }
        tree[best_child].has_path=true;
        next_on_path[best_child]=u;
    }
}

//唯一徒弟自动成为正统（开山大弟子bushi）
void handle_only_children(){
    for(int u=1;u<=n;u++){
        int child=tree[u].first_apprentice;
        if(child==0) continue;
        if (tree[child].next_apprentice==0) {
            tree[child].has_path = true;
            next_on_path[child] = u;
        }
    }
    tree[1].has_path = true;
}//ai提示需要处理

//计算引路者
void calculate_guides(){
    int queue[1000005];
    int front=0,rear=0;
    queue[rear++]=1;
    while(front<rear){
        int u=queue[front++];
        int child = tree[u].first_apprentice;
        while(child!=0){
            queue[rear++]=child;
            child=tree[child].next_apprentice;
        }
        if(u==1){
            tree[u].result=-1;
            continue;
        }
        if(!tree[u].has_path){
            tree[u].result=-1;
            continue;
        }
        int parent=next_on_path[u];
        if(tree[parent].value>tree[u].value){
            tree[u].result = parent;// 如果父节点内力值更高，直接记录
        }else{
            int candidate=tree[parent].result;
            while(candidate!=-1){
                if(tree[candidate].value>tree[u].value){
                    tree[u].result=candidate;
                    break;
                }
                candidate=tree[candidate].result;
            }
            if(candidate==-1){
                tree[u].result=-1;
            }
        }
    }
}

int main(){
    scanf("%d",&n);
    for(int i=1;i<=n;i++){
        tree[i].master=0;
        tree[i].first_apprentice=0;
        tree[i].next_apprentice=0;
        tree[i].result=-1;
        tree[i].has_path=false;
        next_on_path[i]=-1;
    }
    for(int i=1;i<=n;i++) {
        int di;
        scanf("%d",&di);
        if(di>0){
            int prev=0;
            for(int j=0;j<di;j++){
                int ch;
                scanf("%d",&ch);
                tree[ch].master=i;
                if(j==0){
                    tree[i].first_apprentice=ch;
                }else{
                    tree[prev].next_apprentice=ch;
                }
                prev=ch;
            }
        }
    }
    for(int i=1;i<=n;i++){
        scanf("%d",&tree[i].value);
    }
    compute_subtree_sums();
    determine_orthodox_disciples();
    handle_only_children();
    calculate_guides();
    for(int i=1;i<=n;i++){
        printf("%d\n",tree[i].result);
    }
    return 0;
}