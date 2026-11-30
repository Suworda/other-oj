#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const int M = 1000000007;
ll dp[1005][1005];
ll C[1005][1005];
ll fact[1005];

ll f(int n, int m, int k){
    if(k == m){
        return fact[n-m]%M;

    }else if(k == 0){
        if(dp[n][m]) return dp[n][m];
        ll rst = fact[n];
        for(int i=1; i<=m; i++){
            rst -= f(n, m, i);
            if(rst < 0) rst += M;
        }

        return dp[n][m] = rst%M;

    }else{
        return C[m][k]*f(n-k, m-k, 0)%M;
    }
}

void sol(int t){
    int n,m,k;
    cin>>n>>m>>k;
    cout<<"Case "<<t<<": "<<f(n,m,k)<<'\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    for(int i=0; i<=1000; i++){
        C[i][0] = 1;
    }
    for(int i=1; i<=1000; i++){
        for(int j=1; j<=i; j++){
            C[i][j] = (C[i-1][j] + C[i-1][j-1])%M;
        }
    }
    
    fact[0] = 1;
    for(int i=1; i<=1000; i++){
        fact[i] = fact[i-1]*i%M;
    }


    int t;
    cin>>t;
    for(int i=1; i<=t; i++) sol(i);

}