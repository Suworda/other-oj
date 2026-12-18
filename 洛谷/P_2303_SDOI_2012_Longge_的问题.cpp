#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int phi(int n){
    int rst = n;
    int x = n;

    for(int i=2; i*i<=x; i++){
        if(x % i == 0){
            rst -= rst/i;
        }
        while(x % i == 0) x /= i;
    }

    if(x > 1) return rst - rst/x;
    return rst;
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    
    vector<int> v;
    for(int i=1; i*i<=n; i++){
        if(n % i == 0){
            v.push_back(i);
            if(i != n/i) v.push_back(n/i);
        }
    }

    int ans = 0;

    for(int x: v){
        ans += x * phi(n/x);
    }

    cout << ans << '\n';

}