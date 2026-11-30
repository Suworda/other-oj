#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const ll INF = 4e18;
int dis[105][105];

void sol(){
    int n, m;
    cin>>n>>m;
    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(i != j) dis[i][j] = INF;
        }
    }

    while(m--){
        int a,b;
        cin>>a>>b;
        dis[a][b] = 1;
        dis[b][a] = 1;
    }

    for(int k=0; k<n; k++){
        for(int i=0; i<n; i++){
            for(int j=0; j<n; j++){
                dis[i][j] = min(dis[i][j], dis[i][k] + dis[k][j]);
            }
        }
    }


    int s, t;
    cin>>s>>t;
    int ans = 0;
    for(int i=0; i<n; i++){
        ans = max(ans, dis[s][i] + dis[i][t]);
    }

    cout<<ans<<'\n';

}

signed main(){
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    
    int t;
    cin>>t;
    for(int i=1; i<=t; i++){
        cout<<"Case "<<i<<": ";
        sol();
    }

}