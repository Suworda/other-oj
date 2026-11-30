#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll INF = 1e9;

mt19937 rng(time(NULL));

struct Treap{
    struct Node{
        Node *l=0, *r=0;
        int sz=1, pri;
        bool rev = 0;
        int val=0, sum=0;
        int mx_suf_sum, mx_pre_sum, mx_sum;
        bool has_set_tag = 0;
        int set_tag=0;
        Node(int _val): val(_val), mx_sum(val), mx_suf_sum(val), mx_pre_sum(val), sum(val), pri(rng()){}

        void apply_rev_tag(){
            rev ^= 1;

            swap(l, r);
            swap(mx_pre_sum, mx_suf_sum);
        }

        void apply_set_tag(int x){
            set_tag = x;
            has_set_tag = true;

            val = x;
            sum = x*sz;
            mx_sum = mx_pre_sum = mx_suf_sum = max(x, x*sz);
        }

        void pull(){
            sz = 1;
            sum = val;
            mx_sum = val;
            mx_suf_sum = -INF;
            mx_pre_sum = -INF;

            
            for(auto i:{l,r}){
                if(i){
                    sz += i->sz;
                    sum += i->sum;
                }
            }

            if(sz == 1){
                mx_suf_sum = mx_pre_sum = val;
            }
            
            if(l && r){
                mx_sum = max({mx_sum, l->mx_suf_sum + val, val + r->mx_pre_sum, l->mx_suf_sum + val + r->mx_pre_sum});
                mx_pre_sum = max({mx_pre_sum, l->sum + val, l->sum + val + r->mx_pre_sum});
                mx_suf_sum = max({mx_suf_sum, val + r->sum, l->mx_suf_sum + val + r->sum});

            }
            else{
                if(l){
                    mx_sum = max(mx_sum, l->mx_suf_sum + val);
                    mx_pre_sum = max({mx_pre_sum, l->sum + val});
                    mx_suf_sum = max({mx_suf_sum, val, l->mx_suf_sum + val});

                }
                else if(r){
                    mx_sum = max(mx_sum, val + r->mx_pre_sum);
                    mx_pre_sum = max({mx_pre_sum, val, val + r->mx_pre_sum});
                    mx_suf_sum = max({mx_suf_sum, val + r->sum});

                }
            }

            if(l && r){
                mx_sum = max({mx_sum, l->mx_sum, r->mx_sum});
                mx_pre_sum = max({mx_pre_sum, l->mx_pre_sum});
                mx_suf_sum = max({mx_suf_sum, r->mx_suf_sum});

            }
            else{
                if(l){
                    mx_sum = max({mx_sum, l->mx_sum});
                    mx_pre_sum = max({mx_pre_sum, l->mx_pre_sum});
                }
                else if(r){
                    mx_sum = max({mx_sum, r->mx_sum});
                    mx_suf_sum = max({mx_suf_sum, r->mx_suf_sum});
                }
            }
        }

        void push(){
            if(has_set_tag){
                for(auto i:{l,r}){
                    if(i) i->apply_set_tag(set_tag);
                }
                has_set_tag = 0;
                
            }
            if(rev){
                for(auto i:{l,r}){
                    if(i) i->apply_rev_tag();
                }
                rev = 0;
            }

        }
    };

    Node *root = nullptr;

    int size(Node *rt){
        return rt ? rt->sz : 0;
    }

    pair<Node*, Node*> split(Node *rt, int k){
        if(!rt) return {nullptr, nullptr};

        rt->push();

        if(size(rt->l)+1 <= k){
            auto [a,b] = split(rt->r, k - (size(rt->l)+1));

            rt->r = a;
            rt->pull();

            return {rt, b};
        }
        else{
            auto [a,b] = split(rt->l, k);

            rt->l = b;
            rt->pull();

            return {a, rt};
        }
    }

    Node *merge(Node *a, Node *b){
        if(!a) return b;
        if(!b) return a;

        a->push();
        b->push();

        if(a->pri > b->pri){
            a->r = merge(a->r, b);
            a->pull();
            return a;
        }
        else{
            b->l = merge(a, b->l);
            b->pull();
            return b;
        }
    }

    void insert(int p, Node*b){
        auto [a, c] = split(root, p-1);
        root = merge(merge(a, b), c);
    }
    
    void destroy(Node *rt){
        if(!rt) return;
        destroy(rt->l);
        destroy(rt->r);

        delete rt;
    }

    void erase(int l, int r){
        if(l > r) return;
        
        auto [ab, c] = split(root, r);
        auto [a,b] = split(ab, l-1);

        destroy(b);

        root = merge(a, c);
    }

    void reverse(int l, int r){
        if(l > r) return;
        
        auto [ab, c] = split(root, r);
        auto [a,b] = split(ab, l-1);

        b->apply_rev_tag();

        root = merge(merge(a, b), c);
    }

    void append(int x){
        root = merge(root, new Node(x));
    }

    int query_sum(int l, int r){
        if(l > r) return 0;

        auto [ab,c] = split(root, r);
        auto [a, b] = split(ab, l-1);

        int ans = b->sum;

        root = merge(merge(a, b), c);

        return ans;
    }

    void set(int l, int r, int x){
        if(l > r) return;
        
        auto [ab, c] = split(root, r);
        auto [a,b] = split(ab, l-1);

        b->apply_set_tag(x);

        root = merge(merge(a, b), c);
    }

    void dfs(Node *rt, string sp){
        if(!rt) return;
        cout << sp << rt->val << ' ' << rt->sum << ' ' << rt->mx_pre_sum << ' ' << rt->mx_suf_sum << ' ' << rt->mx_sum << '\n';
        rt->push();
        cout << sp << "L:\n"; dfs(rt->l, sp + "  ");
        cout << sp << "R:\n"; dfs(rt->r, sp + "  ");
    }

};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, m;
    cin>>n>>m;

    Treap trp;

    for(int i=1; i<=n; i++){
        int x;
        cin>>x;
        trp.append(x);
    }

    while(m--){
        string ty;
        cin>>ty;
        int p, tot, c;
        if(ty[0] == 'I'){ //
            cin>>p>>tot;
            Treap b;
            for(int i=1; i<=tot; i++){
                cin>>c;
                b.append(c);
            }
            trp.insert(p+1, b.root);
        }
        else if(ty[0] == 'D'){
            cin>>p>>tot;
            trp.erase(p, p+tot-1);
        }
        else if(ty == "MAKE-SAME"){
            cin>>p>>tot>>c;
            trp.set(p, p+tot-1, c);
        }
        else if(ty[0] == 'R'){
            cin>>p>>tot;
            trp.reverse(p, p+tot-1);
        }
        else if(ty[0] == 'G'){
            cin>>p>>tot;
            cout << trp.query_sum(p, p+tot-1) << '\n';
        }
        else{
            cout << trp.root->mx_sum << '\n';
        }
    }
}