#include <cstdio>
#include <climits>
#include <cstdlib>
using namespace std;

int d,n;

struct Point{
    int coords[5];
}; //类似向量，最多五维
Point points[100010];
Point* strs[100010];

class KdNode{
public:
    Point minBound,maxBound;//节点包含点的边界
    Point *leafList;
    int leafCount;
    int splitDim,splitVal;
    KdNode *left,*right;
    KdNode():leafList(NULL),leafCount(0),left(NULL),right(NULL){}
};

void my_swap(Point** a,Point** b){
    Point* temp=*a;
    *a=*b;
    *b=temp;
}

//返回strs中按spiltDim排序的第k小的元素
Point* quickSelect(Point** strs,int left,int right,int k,int splitDim){
    if(left==right) return strs[left];
    int random=left+rand()%(right-left+1);
    Point* ran=strs[random];
    my_swap(&strs[random],&strs[right]);
    int store=left;//存储小于基准值的元素位置
    for(int i=left;i<right;i++){
        if(strs[i]->coords[splitDim] < ran->coords[splitDim]){
            my_swap(&strs[store],&strs[i]);
            store++;
        }
    }
    my_swap(&strs[store],&strs[right]);//把基准值移到应该在的位置
    if(store==k){
        return strs[store];
    }else if(store<k){
        return quickSelect(strs,store+1,right,k,splitDim);
    }else{
        return quickSelect(strs,left,store-1,k,splitDim);
    }
}

void midPoint(Point ** strs,int left,int right,int mid,int splitdim){
    if(left>=right) return;
    quickSelect(strs,left,right,mid,splitdim);
}


long long distance(const Point& a,const Point& b){
    long long res=0;
    for(int i=0;i<d;i++){
        long long m=(long long)a.coords[i]-b.coords[i];
        res+=m*m;
    }
    return res;
}

long long minBorderDistance(const Point&query,const Point& minBound,const Point& maxBound){
    long long res=0;
    for(int i=0;i<d;i++){
        if(query.coords[i]<minBound.coords[i]){
            long long diff=(long long)minBound.coords[i]-query.coords[i];
            res+=diff*diff;
        }else if(query.coords[i]>maxBound.coords[i]){
            long long diff=(long long)query.coords[i]-maxBound.coords[i];
            res+=diff*diff;
        }
    }
    //如果在内部贡献为0，也就是res没被修改，直接返回0
    return res;
}

const int leafMax=16;

//内部节点只存分割信息不存实际数据，叶子节点存实际数据
KdNode* buildTree(Point** strs,int count,int depth){
    if(count==0) return NULL;
    KdNode* node=new KdNode();
    if(count<=leafMax){
        node->leafList=new Point[count];
        node->leafCount=count;
        for(int i=0;i<d;i++){
            node->minBound.coords[i]=strs[0]->coords[i];
            node->maxBound.coords[i]=strs[0]->coords[i];//将初始边框值设为第一个点的坐标
        }
        for(int j=0;j<d;j++){
            node->leafList[0].coords[j]=strs[0]->coords[j];
        }
        for(int i=1;i<count;i++){
            for(int j=0;j<d;j++){
                node->leafList[i].coords[j]=strs[i]->coords[j];
                if(strs[i]->coords[j]<node->minBound.coords[j])
                    node->minBound.coords[j]=strs[i]->coords[j];
                if(strs[i]->coords[j]>node->maxBound.coords[j])
                    node->maxBound.coords[j]=strs[i]->coords[j];
            }
        }
        return node;
    }
    node->splitDim=depth%d;//决定节点按哪个坐标轴来分割空间
    int mid=count/2;
    midPoint(strs,0,count-1,mid,node->splitDim);//找到中位数就可以平衡树，使深度约等于logn
    node->splitVal=strs[mid]->coords[node->splitDim];//记录分割平面的具体值
    for(int i=0;i<d;i++){
            node->minBound.coords[i]=strs[0]->coords[i];
            node->maxBound.coords[i]=strs[0]->coords[i];//将初始边框值设为第一个点的坐标
    }
    for(int i=1;i<count;i++){
        for(int j=0;j<d;j++){
            node->leafList[i].coords[j]=strs[i]->coords[j];
            if(strs[i]->coords[j]<node->minBound.coords[j])
                node->minBound.coords[j]=strs[i]->coords[j];
            if(strs[i]->coords[j]>node->maxBound.coords[j])
                node->maxBound.coords[j]=strs[i]->coords[j];
            }
        }//快排重排数组，重新计算边界框
        node->left=buildTree(strs,mid,depth+1);
        node->right=buildTree(strs+mid,count-mid,depth+1);
        return node;
}

void queryTree(KdNode* node,const Point& query,long long& bestDis){
    if(!node) return;
    if(node->leafCount>0){//如果是叶子节点就直接计算
        for(int i=0;i<node->leafCount;i++){
            long long dis=distance(query,node->leafList[i]);
            if(dis<bestDis){
                bestDis=dis;
            }
        }
        return;
    }
    long long leftDis=LLONG_MAX,rightDis=LLONG_MAX;
    if(node->left){
        leftDis=minBorderDistance(query,node->left->minBound,node->left->maxBound);
    }
    if(node->right){
        rightDis=minBorderDistance(query,node->right->minBound,node->right->maxBound);
    }
    if(leftDis<rightDis){
        if(leftDis<bestDis) {queryTree(node->left,query,bestDis);}
        if(rightDis<bestDis) {queryTree(node->right,query,bestDis);}
    }else {
        if(rightDis<bestDis) {queryTree(node->right,query,bestDis);}
        if(leftDis<bestDis) {queryTree(node->left,query,bestDis);}
    }
}

void deleteTree(KdNode* node) {
    if (!node) return;
    if (node->leafList) {
        delete[] node->leafList;
    }
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}


int main(){
    srand(42);
    scanf("%d %d",&d,&n);
    for(int i=0;i<n;i++){
        for(int j=0;j<d;j++)
            scanf("%d",&points[i].coords[j]);
    }
    for(int i=0;i<n;i++){
        strs[i]=&points[i];
    }
    KdNode* root=buildTree(strs,n,0);
    int q;
    scanf("%d",&q);
    Point query;
    for(int i=0;i<q;i++){
        for(int j=0;j<d;j++){
            scanf("%d",&query.coords[j]);
        }
        long long best=LLONG_MAX;
        queryTree(root,query,best);
        printf("%lld\n",best);
    }
    deleteTree(root);
    return 0;
}