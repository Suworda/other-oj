#include <bits/stdc++.h>
using namespace std;

int n,m;
int nxt[100005];
int pre[100005];

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    cin>>n>>m;
    for(int i=1; i<=n; i++){
        nxt[i] = i-1;
        pre[i] = i+1;
    }
    pre[0] = 1;
    pre[n+1] = n;

    while(m--){
        int ty,x;
        cin>>ty>>x;
        int a = nxt[x];
        int c = pre[x];

        if(ty == 0){
            nxt[c] = a;
            pre[a] = c;

        }else{
            if(a == 0) continue;
            
            int p = nxt[a];
            
            nxt[x] = p; pre[p] = x;
            pre[x] = a; nxt[a] = x;
            pre[a] = c; nxt[c] = a;
        }

    }

    int cur = pre[0];
    while(cur != n + 1){
        cout << cur << ' ';
        cur = pre[cur];
    }





}