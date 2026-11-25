#include <bits/stdc++.h>
using namespace std;

map<int,int> t;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    string s;
    priority_queue<pair<int,int> , vector<pair<int,int>> , greater<pair<int,int>>> pq;
    while(cin>>s && s != "#"){
        int id, time;
        cin>>id>>time;
        t[id] = time;
        pq.push({time,id});
    }

    int k;
    cin>>k;
    while(k--){
        int time = pq.top().first;
        int id = pq.top().second;
        pq.pop();
        cout<<id<<'\n';
        pq.push({time+t[id], id});
    }

    

}