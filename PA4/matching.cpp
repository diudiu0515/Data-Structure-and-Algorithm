#include <iostream>
using namespace std;

char T[2005][1005];//大矩阵
char P[105][105];//目标矩阵
int M,N,m,n,k;
unsigned long long row=131;//行基数
unsigned long long column=23333;//列基数
unsigned long long p1[1005];//行预处理
unsigned long long p2[2005];//列预处理
unsigned long long rowH[2005][1005];//存储大矩阵每行的滚动哈希即存储第i行从列j开始，长度为n的子串的哈希
unsigned long long columnH[2005][1005];//存储大矩阵所有子矩阵的哈希

void preoperate(){
    p1[0]=1;
    for(int i=1;i<=N;i++) p1[i]=p1[i-1]*row;
    p2[0]=1;
    for(int i=1;i<=M;i++) p2[i]=p2[i-1]*column;
    for(int i=0;i<M;i++){//大矩阵每行的滚动哈希
        unsigned long long h=0;
        for(int j=0;j<n;j++){
            h=h*row+(unsigned long long)T[i][j];
        }
        rowH[i][0]=h;
        for(int j=1;j<=N-n;j++){
            h=h*row+(unsigned long long)T[i][j+n-1]-(unsigned long long)T[i][j-1]*p1[n];//T[i][j+n-1]是新进入窗口的字符，T[i][j-1]是移出窗口的字符
            rowH[i][j]=h;
        }
    }
    for(int j=0;j<=N-n;j++){//m*n子矩阵的哈希
        unsigned long long h=0;
        for(int i=0;i<m;i++){
            h=h*column+rowH[i][j];
        }
        columnH[0][j]=h;
        for(int i=1;i<=M-m;i++){
            h=h*column+rowH[i+m-1][j]-rowH[i-1][j]*p2[m];
            columnH[i][j]=h;
        }
    }
}

int main(){
    scanf("%d %d %d %d %d",&M,&N,&m,&n,&k);
    for(int i=0;i<M;i++){
        scanf("%s",T[i]);
    }
    preoperate();
    while(k--){
        unsigned long long targerH=0;//目标矩阵的哈希值
        for(int i=0;i<m;i++){
            scanf("%s",P[i]);
            unsigned long long prh=0;
            for(int j=0;j<n;j++){
                prh=prh*row+(unsigned long long)P[i][j];
            }
            targerH=targerH*column+prh;//计算方法都是类似的
        }
        int count=0;
        for(int i=0;i<=M-m;i++){
            unsigned long long *colrow=columnH[i];
            for(int j=0;j<=N-n;j++){
                if(colrow[j]==targerH) count++;//将哈希值比对即可
            } 
        }
        printf("%d\n",count);
    }
    return 0;
}