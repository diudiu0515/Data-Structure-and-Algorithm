#include <iostream>
#include <cstring>
#include <cstdio> 
using namespace std;

char a[501100];
char b[501100];
int m,n,k;
int dp[2][220];

int search(){
    for(int i=0;i<2*k+1;i++){
        dp[0][i]=100000000;
        dp[1][i]=100000000;
    }
    dp[0][k]=0;
    for(int i=0;i<m;i++){
        int current=i%2,next=(i+1)%2;
        for (int j=0; j<=2*k+1; j++) {
            dp[next][j]=100000000;
        }
        int start=max(0,k-i);
        int end=min(2*k+1,k+n-i);
        for(int d=start;d<=end;d++){
            if(dp[current][d]>k) continue;
            int j=d+i-k;
            if(i<m && j<n && a[i]==b[j]){
                dp[next][d]=min(dp[next][d],dp[current][d]);
            }
            if(i<m && d>0){
                dp[next][d-1]=min(dp[next][d-1],dp[current][d]+1);
            }
            if(j<n && d<2*k+1){
                dp[current][d+1]=min(dp[current][d+1],dp[current][d]+1);
            }
        }
        for(int d=start;d<=end;d++){
            dp[current][d+1]=min(dp[current][d+1],dp[current][d]+1);
        }
    }
    int time=dp[m&1][n-m+k];
    return time;
}

int main(){
    scanf("%d %d %d",&m,&n,&k);
    scanf("%s %s",a,b);
    if(abs(m-n)>k) {
        printf("%d",-1);
        return 0;
    }
    int time=search();
    if(time<=k)
        printf("%d",time);
    else printf("%d",-1);
    return 0;
}