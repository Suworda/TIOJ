#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ll long long

int dr[] = {1, 0, -1, 0};
int dc[] = {0, 1, 0, -1};

bool in(int r, int c, int n, int m){
    return r >= 0 && r <= n+1 && c >= 0 && c <= m+1;
}

void sol(int n, int m){
    vector<vector<int>> h(n+2, vector<int>(m+2));

    for(int i=1; i<=n; i++){
        for(int j=1; j<=m; j++){
            cin >> h[i][j];
        }
    }

    using tiii = tuple<int,int,int>;
    priority_queue<tiii, vector<tiii>, greater<>> pq;
    for(int i=0; i<=n+1; i++){
        for(int j=0; j<=m+1; j++){
            if(i == 0 || j == 0 || i == n+1 || j == m+1) pq.push({0, i, j});
        }
    }

    vector<vector<bool>> vis(n+2, vector<bool>(m+2));
    vector<vector<int>> f(n+2, vector<int>(m+2));

    int ans = 0;

    while(pq.size()){
        auto [cur, r, c] = pq.top(); pq.pop();
        if(vis[r][c]) continue;

        vis[r][c] = 1;
        f[r][c] = cur;

        ans += f[r][c] - h[r][c];

        for(int dir=0; dir<4; dir++){
            int nr = r+dr[dir];
            int nc = c+dc[dir];
            if(!in(nr, nc, n, m)) continue;

            pq.push({max(cur, h[nr][nc]), nr, nc});
        }

    }

    cout << ans << '\n';

    
}

signed main(){
    // ios::sync_with_stdio(false);
    // cin.tie(0);
    
    int n, m;
    while(cin >> n >> m) sol(n, m);

}