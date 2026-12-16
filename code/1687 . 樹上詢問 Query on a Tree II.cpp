#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

struct Tree{
    int n, LOG;
    vector<vector<int>> nxt, up;
    vector<int> dep;

    Tree(int _n): n(_n), LOG(__lg(n)+1), dep(n+1), nxt(n+1), up(LOG, vector<int>(n+1)) {}

    void add_edge(int a, int b){
        nxt[a].push_back(b);
        nxt[b].push_back(a);
    }

    void build(){
        auto dfs = [&](auto &&dfs, int u, int p) -> void {
            dep[u] = dep[p] + 1;
            up[0][u] = p;

            for(int v: nxt[u]){
                if(v == p) continue;
                dfs(dfs, v, u);
            }
        };

        dfs(dfs, 1, 1);

        for(int i=1; i<LOG; i++){
            for(int j=1; j<=n; j++){
                up[i][j] = up[i-1][up[i-1][j]];
            }
        }
    }

    int lca(int x, int y){
        if(dep[x] < dep[y]) swap(x, y);

        x = jump(x, dep[x] - dep[y]);
        
        for(int i=LOG-1; i>=0; i--){
            if(up[i][x] != up[i][y]){
                x = up[i][x];
                y = up[i][y];
            }
        }
        
        if(x == y) return x;
        else return up[0][x];
    }

    int jump(int x, int k){
        for(int i=LOG-1; i>=0; i--){
            if((k >> i) & 1) x = up[i][x];
        }

        return x;
    }

    int kth_on_path(int s, int t, int k){
        int anc = lca(s, t);

        int ds = dep[s] - dep[anc];
        int dt = dep[t] - dep[anc];
        int tot_dis = ds + dt;

        if(k > tot_dis) return -1;
        else if(k <= ds) return jump(s, k);
        else return jump(t, tot_dis - k);
    }
};

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int n, q;
    cin >> n >> q;

    Tree tree(n);

    for(int i=1; i<=n-1; i++){
        int a, b;
        cin >> a >> b;
        tree.add_edge(a, b);
    }

    tree.build();

    while(q--){
        int s, t, k;
        cin >> s >> t >> k;
        cout << tree.kth_on_path(s, t, k) << '\n';
    }
}
