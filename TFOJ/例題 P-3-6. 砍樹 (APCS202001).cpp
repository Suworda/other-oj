#include <bits/stdc++.h>
using namespace std;

int n,L;
int c[100005];
int h[100005];
int stk[100005];
int sn = 0;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin>>n>>L;
    c[n+1] = L;
    for(int i=1; i<=n; i++) cin>>c[i];
    for(int i=1; i<=n; i++) cin>>h[i];
    stk[sn++] = 0;
    
    int cnt=0;
    int ma=0;

    for(int i=1; i<=n+1; i++){
        while(sn > 1 && c[stk[sn-1]] + h[stk[sn-1]] <= c[i]){
            cnt++;
            ma = max(ma, h[stk[sn-1]]);
            sn--;
        }

        if(i == n+1) break;

        if(c[i] - h[i] >= c[stk[sn-1]]){
            cnt++;
            ma = max(ma, h[i]);

        }else{
            stk[sn++] = i;
        }
    }

    cout<<cnt<<'\n'<<ma<<'\n';

}