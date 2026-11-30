#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int t;
int n,m;
vector<pair<vector<int>, char>> q;

bool is_light(int id){
    int x;
    for(auto [v,c]: q){
        int p = v[0];
        if(c == '='){
            for(int i=1; i<=2*p; i++){
                if(v[i] == id) return false;
            }
            
        }else if(c == '<'){
            for(int i=p+1; i<=p*2; i++){
                if(v[i] == id) return false;
            }

        }else{ // >
            for(int i=1; i<=p; i++){
                if(v[i] == id) return false;
            }

        }
    }
    return true;
}

bool is_heavy(int id){
    int x;
    for(auto [v,c]: q){
        int p = v[0];
        if(c == '='){
            for(int i=1; i<=2*p; i++){
                if(v[i] == id) return false;
            }
            
        }else if(c == '<'){
            for(int i=1; i<=p; i++){
                if(v[i] == id) return false;
            }
            
        }else{ // >
            for(int i=p+1; i<=p*2; i++){
                if(v[i] == id) return false;
            }

        }
    }
    return true;
}

bool is_true(int id){

    if(!is_light(id) && !is_heavy(id)) return true;

    return false;
}

void sol(){
    q.clear();
    cin>>n>>m;
    q.resize(m);
    for(int i=0; i<m; i++){
        int p;
        cin>>p;
        q[i].first.push_back(p);
        for(int j=0; j<2*p; j++){
            int id;
            cin>>id;
            q[i].first.push_back(id);
        }

        char c;
        cin>>c;
        q[i].second = c;
    }
    
    int ans = 0;
    for(int i=1; i<=n; i++){
        if(!is_true(i)){
            if(ans){
                cout<<0<<'\n';
                return;
            }
            ans = i;
        }
    }

    cout<<ans<<'\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin>>t;
    while(t--){
        sol();
        if(t > 0) cout<<'\n';
    }

}