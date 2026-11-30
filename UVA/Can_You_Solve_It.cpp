#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int rst[200006];

ll f(int x, int y){
    int ans = rst[x+y];
    ans += x;

    return ans;
}

void sol(int th){
    int x1,x2,y1,y2;
    cin>>x1>>y1>>x2>>y2;

    int a = f(x1, y1);
    int b = f(x2, y2);

    cout<<"Case "<<th<<": "<<b - a<<'\n';

}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin>>n;

    for(int i=1; i<=200000; i++) rst[i] = rst[i-1]+i;

    for(int i=1; i<=n; i++) sol(i);

    
    

}