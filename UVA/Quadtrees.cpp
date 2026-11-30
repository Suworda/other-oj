#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int id;
bool black[50][50];

void dfs(int r1, int c1, int n, string &s){
    id++;
    // cerr<<r1<<' '<<c1<<' '<<n<<' '<<id<<'\n';
    if(id >= s.size()) return;

    if(s[id] == 'p'){
        int r2 = r1 + n/2;
        int c2 = c1 + n/2;
        dfs(r1,c2,n/2,s);
        dfs(r1,c1,n/2,s);
        dfs(r2,c1,n/2,s);
        dfs(r2,c2,n/2,s);

    }else if(s[id] == 'f'){
        for(int i=r1; i<r1+n; i++){
            for(int j=c1; j<c1+n; j++){
                black[i][j] = 1;
            }
        }
    }
}

void sol(){
    for(int i=1; i<=32; i++){
        for(int j=1; j<=32; j++){
            black[i][j] = 0;
        }
    }

    string s1,s2;
    cin>>s1>>s2;

    id = -1;
    dfs(1,1,32,s1);
    id = -1;
    dfs(1,1,32,s2);

    int ans = 0;
    for(int i=1; i<=32; i++){
        for(int j=1; j<=32; j++){
            // if(black[i][j]) cout<<'#';
            // else cout<<'.';
            // cout<<' ';
            ans += black[i][j];
        }
        // cout<<'\n';
    }

    cout<<"There are "<<ans<<" black pixels.\n";
}

signed main(){
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    
    int t;
    cin>>t;
    while(t--) sol();

}