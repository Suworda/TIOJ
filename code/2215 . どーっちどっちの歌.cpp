#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

struct Tree{
    int n, LOG, ans=0;
    vector<int> dep;
    vector<vector<int>> nxt, up;
    int U=1, V=1;

    Tree(int _n): n(_n), 
        LOG(__lg(n)+1), 
        nxt(n+1), 
        dep(n+1),
        up(LOG, vector<int>(n+1)){
    }

    void add_edge(int a, int b){
        nxt[a].push_back(b);
        nxt[b].push_back(a);
        up[0][a] = b;
        dep[a] = dep[b]+1;

        for(int i=1; i<LOG; i++){
            up[i][a] = up[i-1][up[i-1][a]];
        }

        int x = get_dis(a, U);
        int y = get_dis(a, V);

        if(x > y){
            if(x > ans){
                ans = x;
                V = a;
            }
        }
        else{
            if(y > ans){
                ans = y;
                U = a;
            }
        }
    }

    int jump(int u, int k){
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) u = up[i][u];
        }

        return u;
    }

    int lca(int a, int b){
        if(dep[a] < dep[b]) swap(a, b);

        a = jump(a, dep[a] - dep[b]);

        for(int i=LOG-1; i>=0; i--){
            if(up[i][a] != up[i][b]){
                a = up[i][a];
                b = up[i][b];
            }
        }

        if(a == b) return a;
        return up[0][a];
    }

    int get_dis(int a, int b){
        int anc = lca(a, b);
        return (dep[a] - dep[anc]) + (dep[b] - dep[anc]); 
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n;
    cin >> n;
    Tree tree(n);

    for(int i=2; i<=n; i++){
        int p;
        cin >> p;
        tree.add_edge(i, p);
        cout << tree.ans << '\n';
    }
}