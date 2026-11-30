#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

signed main(){
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    cout<<fixed<<setprecision(6);
    double s,a;
    double pi = acos(-1);
    string ty;

    while(cin>>s>>a>>ty){
        double r = s+6440;
        if(ty == "min"){
            a /= 60;
        }
        a = (int)(a*60) % (360*60);
        a /= 60;
        if(a > 180) a = 360 - a;
        cout<<2*pi*r*a/360<<' ';
        cout<<abs(r*sin(pi/180*a/2)*2)<<'\n';
            
        
    }

    
    

}