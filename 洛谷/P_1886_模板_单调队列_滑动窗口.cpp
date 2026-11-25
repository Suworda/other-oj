#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, k;
    cin>>n>>k;
    vector<int> a(n+1);
    for(int i=1; i<=n; i++) cin>>a[i];

    vector<int> dq(n+1);
    int head = 1, tail = 0;
    for(int i=1; i<=n; i++){
        while(head <= tail && dq[head] <= i-k){
            head++;
        }

        while(head <= tail && a[dq[tail]] >= a[i]){
            tail--;
        }

        dq[++tail] = i;

        if(i >= k) cout << a[dq[head]] << ' ';
    }

    cout << '\n';

    head = 1, tail = 0;
    for(int i=1; i<=n; i++){
        while(head <= tail && dq[head] <= i-k){
            head++;
        }

        while(head <= tail && a[dq[tail]] <= a[i]){
            tail--;
        }

        dq[++tail] = i;

        if(i >= k) cout << a[dq[head]] << ' ';
    }
    cout << '\n';

}


