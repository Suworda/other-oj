#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long
const ll INF = 4e18;
const int LOG = 20;

struct Graph{
    int n;
    vector<vector<int>> nxt, pre;

    Graph(int _n): n(_n), nxt(n+1), pre(n+1){}

    void add_edge(int a, int b){
        nxt[a].push_back(b);
        pre[b].push_back(a);
    }

    vector<int> build_dom(int root = 1) const {
        vector<vector<int>> bucket(n+1);
        vector<int> idom(n+1);
        vector<int> dfn(n+1), order(n+1);
        vector<int> pa(n+1), sdom(n+1);

        vector<int> fa(n+1), label(n+1);
        iota(fa.begin(), fa.end(), 0);
        iota(label.begin(), label.end(), 0);

        int timer = 0;

        auto dfs = [&](auto &&dfs, int u, int p) -> void {
            if(dfn[u]) return;
            dfn[u] = ++timer;
            order[timer] = u;
            pa[u] = p;

            for(int v: nxt[u]){
                if(!dfn[v]) dfs(dfs, v, u);
            }
        };

        auto min_sdom_dfn = [&](int x) -> int {
            return dfn[sdom[label[x]]];
        };

        auto compress = [&](auto &&compress, int u) -> void {
            int p = fa[u];

            if(fa[p] == p) return;

            compress(compress, p);

            if(min_sdom_dfn(p) < min_sdom_dfn(u)){
                label[u] = label[p];
            }
            fa[u] = fa[p];
        };

        dfs(dfs, root, 0);

        for(int i=timer; i>=1; i--){
            int v = order[i];
            
            for(int x: bucket[v]){
                compress(compress, x);

                int u = label[x];

                if(sdom[u] == sdom[x]){
                    idom[x] = sdom[x];
                }
                else{
                    idom[x] = u;
                }

            }

            if(i == 1) break;
            
            int best = dfn[pa[v]];
            
            for(int x: pre[v]){
                if(!dfn[x] || x == v) continue;

                if(dfn[x] < i){
                    best = min(best, dfn[x]);
                }
                else{
                    compress(compress, x);
                    best = min(best, min_sdom_dfn(x));
                }
            }

            sdom[v] = order[best];
            bucket[sdom[v]].push_back(v);
            fa[v] = pa[v];
        }

        for(int i=2; i<=timer; i++){
            int v = order[i];
            if(idom[v] != sdom[v]){
                idom[v] = idom[idom[v]];
            }
        }

        idom[root] = root;

        return idom;
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n, m, s;
    cin >> n >> m >> s; s++;

    Graph g(n);

    while(m--){
        int a, b;
        cin >> a >> b; a++; b++;
        g.add_edge(a, b);
    }

    auto idom = g.build_dom(s);

    for(int i=1; i<=n; i++){
        cout << idom[i]-1 << ' ';
    }

    cout << '\n';
}