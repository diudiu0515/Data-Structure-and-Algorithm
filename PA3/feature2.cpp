#include "feature.h"
#include <stdlib.h>

struct Feature{
    int id;
    int weight;
    int value;
    long long contribution;
    int abs_weight;
};

struct AbsNode{
    int id;
    int abs_weight;
    int priority;//Treap的随机优先级
    long long contribution; 
    long long subtree_sum; 
    int size;     
    struct AbsNode *left,*right;
};

// 按权重排序的Treap节点，用于找第k大
struct WeightNode{
    int id;
    int weight;
    int priority;
    int size;
    struct WeightNode *left,*right;
};

static Feature *features=NULL;//特征数组索引从1开始
static AbsNode *abs_root=NULL;
static WeightNode *weight_root=NULL;
static int n;

static int myabs(int x){ return x<0 ? -x:x;}

//更新绝对值Treap节点的子树统计信息，包括大小和贡献值总和
static void update_abs_node(AbsNode* node){
    if(!node) return;
    node->size=1;
    node->subtree_sum=node->contribution;
    if(node->left){
        node->size+=node->left->size;
        node->subtree_sum+=node->left->subtree_sum;
    }
    if(node->right){
        node->size+=node->right->size;
        node->subtree_sum+=node->right->subtree_sum;
    }
}

static AbsNode* create_abs_node(int id,int abs_weight,long long contribution){
    AbsNode* node=(AbsNode*)malloc(sizeof(AbsNode));
    node->id=id;
    node->abs_weight=abs_weight;
    node->contribution=contribution;
    node->priority=rand();
    node->size=1;
    node->subtree_sum=contribution;
    node->left=node->right=NULL;
    return node;
}

//左右旋，可以调整treap
static AbsNode* abs_rotate_right(AbsNode* y){
    AbsNode* x=y->left;
    y->left=x->right;
    x->right=y;
    update_abs_node(y);
    update_abs_node(x);
    return x;
}

static AbsNode* abs_rotate_left(AbsNode* x){
    AbsNode* y=x->right;
    x->right=y->left;
    y->left=x;
    update_abs_node(x);
    update_abs_node(y);
    return y;
}

//向绝对值Treap中插入新节点
static AbsNode* abs_insert(AbsNode* root,AbsNode* node){
    if(!root) return node;
    if(node->abs_weight>root->abs_weight || (node->abs_weight==root->abs_weight && node->id<root->id)){
        root->left=abs_insert(root->left,node);
        update_abs_node(root);
        if(root->left->priority>root->priority){
            root=abs_rotate_right(root);
        }
    }else{
        root->right=abs_insert(root->right,node);
        update_abs_node(root);
        if(root->right->priority>root->priority){
            root=abs_rotate_left(root);
        }
    }
    return root;
}

static AbsNode* abs_delete(AbsNode* root,int id,int abs_weight){
    if(!root) return NULL;
    if(abs_weight>root->abs_weight || (abs_weight==root->abs_weight && id<root->id)){
        root->left=abs_delete(root->left,id,abs_weight);
        update_abs_node(root);
    }else if(abs_weight<root->abs_weight || (abs_weight==root->abs_weight && id>root->id)){
        root->right=abs_delete(root->right,id,abs_weight);
        update_abs_node(root);
    }else{
        if(!root->left || !root->right){
            AbsNode* temp=root->left ? root->left:root->right;
            free(root);
            return temp;
        }
        if(root->left->priority>root->right->priority){
            root=abs_rotate_right(root);
            root->right=abs_delete(root->right,id,abs_weight);
            update_abs_node(root);
        }else{
            root=abs_rotate_left(root);
            root->left=abs_delete(root->left,id,abs_weight);
            update_abs_node(root);
        }
    }
    return root;
}

// 查找第k个节点的贡献和即前k个的总和
static long long abs_query_kth_sum(AbsNode* root,int k){
    if(!root || k<=0) return 0;
    int left_size=root->left ? root->left->size:0;
    if(k<=left_size){
        return abs_query_kth_sum(root->left,k);
    }else if(k==left_size+1){
        long long left_sum =root->left ? root->left->subtree_sum:0;
        return left_sum + root->contribution;
    }else{
        long long left_sum=root->left ? root->left->subtree_sum:0;
        return left_sum+root->contribution+abs_query_kth_sum(root->right, k-left_size-1);
    }
}

static AbsNode* abs_update_contribution(AbsNode* root,int id,int abs_weight,long long new_contribution){
    if(!root) return NULL;
    if(abs_weight>root->abs_weight || (abs_weight==root->abs_weight && id<root->id)){
        root->left=abs_update_contribution(root->left,id,abs_weight,new_contribution);
        update_abs_node(root);
    }else if(abs_weight<root->abs_weight || (abs_weight==root->abs_weight && id>root->id)){
        root->right=abs_update_contribution(root->right,id,abs_weight,new_contribution);
        update_abs_node(root);
    }else{
        root->contribution=new_contribution;
        update_abs_node(root);
    }
    return root;
}

//权重treap节点
static WeightNode* create_weight_node(int id,int weight){
    WeightNode* node=(WeightNode*)malloc(sizeof(WeightNode));
    node->id=id;
    node->weight=weight;
    node->priority=rand();
    node->size=1;
    node->left=node->right=NULL;
    return node;
}

static void update_weight_size(WeightNode* node){
    if(!node) return;
    node->size=1;
    if(node->left) node->size+=node->left->size;
    if(node->right) node->size+=node->right->size;
}

static WeightNode* weight_rotate_right(WeightNode* y){
    WeightNode* x=y->left;
    y->left=x->right;
    x->right=y;
    update_weight_size(y);
    update_weight_size(x);
    return x;
}

static WeightNode* weight_rotate_left(WeightNode* x){
    WeightNode* y=x->right;
    x->right=y->left;
    y->left=x;
    update_weight_size(x);
    update_weight_size(y);
    return y;
}

static WeightNode* weight_insert(WeightNode* root,WeightNode* node){
    if(!root) return node;
    if(node->weight>root->weight || (node->weight==root->weight && node->id<root->id)){
        root->left=weight_insert(root->left,node);
        update_weight_size(root);
        if(root->left->priority>root->priority){
            root=weight_rotate_right(root);
        }
    }else{
        root->right=weight_insert(root->right,node);
        update_weight_size(root);
        if(root->right->priority>root->priority){
            root=weight_rotate_left(root);
        }
    }
    return root;
}

static WeightNode* weight_delete(WeightNode* root,int id,int weight){
    if(!root) return NULL;
    if(weight>root->weight || (weight==root->weight && id<root->id)){
        root->left=weight_delete(root->left,id,weight);
        update_weight_size(root);
    }else if(weight<root->weight || (weight==root->weight && id>root->id)){
        root->right=weight_delete(root->right,id,weight);
        update_weight_size(root);
    }else{
        if(!root->left || !root->right){
            WeightNode* temp=root->left ? root->left:root->right;
            free(root);
            return temp;
        }
        if(root->left->priority>root->right->priority){
            root=weight_rotate_right(root);
            root->right=weight_delete(root->right,id,weight);
            update_weight_size(root);
        }else{
            root=weight_rotate_left(root);
            root->left=weight_delete(root->left,id,weight);
            update_weight_size(root);
        }
    }
    return root;
}

static int find_kth_weight(WeightNode* root,int k){
    while(root){
        int left_size=root->left ? root->left->size:0;
        if(k==left_size+1){
            return root->id;
        }else if(k<=left_size){
            root=root->left;
        }else{
            k-=left_size+1;
            root=root->right;
        }
    }
    return -1;
}

void init(int _n,const int *w,const int *x){
    n=_n;
    features=(Feature*)malloc((n + 1)*sizeof(Feature));
    srand(12345);
    for(int i=1;i<=n;i++){
        features[i].id=i;
        features[i].weight=w[i];
        features[i].value=x[i];
        features[i].abs_weight=myabs(w[i]);
        features[i].contribution=(long long)w[i]*x[i];
        AbsNode* abs_node=create_abs_node(i, features[i].abs_weight,features[i].contribution);
        abs_root=abs_insert(abs_root,abs_node);
        WeightNode* weight_node=create_weight_node(i,w[i]);
        weight_root=weight_insert(weight_root,weight_node);
    }
}

void modify_weight(int i,int w){
    int old_abs=features[i].abs_weight;
    int old_weight=features[i].weight;
    abs_root=abs_delete(abs_root,i,old_abs);
    weight_root=weight_delete(weight_root,i,old_weight);
    features[i].weight=w;
    features[i].abs_weight=myabs(w);
    features[i].contribution=(long long)w*features[i].value;
    AbsNode* abs_node=create_abs_node(i,features[i].abs_weight,features[i].contribution);
    abs_root=abs_insert(abs_root,abs_node);
    WeightNode* weight_node=create_weight_node(i,w);
    weight_root=weight_insert(weight_root,weight_node);
}

void modify_value(int k,int x){
    int id=find_kth_weight(weight_root,k);
    long long old_contribution=features[id].contribution;
    features[id].value=x;
    features[id].contribution=(long long)features[id].weight*x;
    abs_root=abs_update_contribution(abs_root,id,features[id].abs_weight,features[id].contribution);
}

long long calculate(int k){
    return abs_query_kth_sum(abs_root,k);
}