#include "bits/stdc++.h"
using namespace std;

#ifndef DeBuG
#define dbg(...)
#define TT template <typename T
#endif

#define int int64_t
#define endl '\n'
#define sz(x) (int) (x).size()
#define all(x) begin(x), end(x)
#define rep(i,a,b) for(int i=a; i<(b); ++i)
TT> using V = vector<T>; using vi = V<int>;
using ll = long long; using pii=pair<int,int>;

const int INF = 1e16;
void solve(int cs) {
    int n, m, s, d;
    cin >> n >> m >> s >> d;
    vi u(m), v(m), w(m);
    for (auto& i : u) cin >> i;
    for (auto& i : v) cin >> i;
    for (auto& i : w) cin >> i;

    V<V<pii>> g(n + 1);
    rep(i, 0, m) g[u[i]].push_back({w[i], v[i]});

    V<int> par(n + 1, -1);
    V<bool> vis(n + 1);
    V<int> dis(n + 1, INF); dis[s] = 0;
    priority_queue<pii, V<pii>, greater<pii>> pq; pq.push({0, s});
    while (sz(pq)) {
        auto [w1, u] = pq.top();
        pq.pop();

        if (vis[u]) continue;
        vis[u] = 1;

        for (auto& [w2, v] : g[u]) {
            if (w1 + w2 < dis[v]) {
                dis[v] = w1 + w2;
                par[v] = u;
                pq.push({dis[v], v});
            }
        }
    }
    if (dis[d] == INF) cout << -1 << endl;
    else {
        cout << dis[d] << endl;
        V<int> path;
        for (int u = d; u != -1; u = par[u]) path.push_back(u);
        reverse(all(path));
        for (auto& i : path) cout << i << " ";
        cout << endl;
    }
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
