#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

const ll INF = 4e18;
ll dis[1005];

void sol(){
    int n,m;
    cin>>n>>m;
    for(int i=1; i<=n; i++){
        dis[i] = INF;
    }
    vector<tuple<int,int,int>> e;
    while(m--){
        int u,v,w;
        cin>>u>>v>>w;
        e.push_back({u,v,w});
    }

    bool ans = 0;
    for(int i=0; i<n; i++){
        for(auto &[u,v,w]: e){
            if(dis[u] + w < dis[v]){
                if(i == n-1) ans = 1;
                dis[v] = dis[u] + w;
            }
        }
    }
    cout << (ans ? "possible" : "not possible") << '\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int t;
    cin>>t;
    while(t--) sol();

}