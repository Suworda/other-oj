#include <iostream>
#include <iomanip>
#include <map>
using namespace std;
#define int long long
#define ll long long

double x,y;

void sol(){
    map<pair<double,double>, int> cnt;
    for(int i=0; i<4; i++){
        if (!(cin >> x >> y)) return;
        cnt[{x,y}]++;
    }

    double ax=0, ay=0;
    for(auto &[p,n]: cnt){
        auto [x,y] = p;
        if(n == 1){
            ax += x;
            ay += y;
        }else{
            ax -= x;
            ay -= y;
        }
    }

    cout<<fixed<<setprecision(3)<<ax<<' '<<ay<<'\n';
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    while(!cin.eof()) sol();
    

}