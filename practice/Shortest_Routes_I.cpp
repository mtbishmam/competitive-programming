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

const int INF = 1e18;
void solve(int cs) {
    int n, m; cin >> n >> m;
    using ob = array<int, 3>;
    V<ob> edges(m); for (auto& [x, y, z] : edges) cin >> x >> y >> z;

    V<V<pii>> g(n + 1);
    for (auto& [x, y, z] : edges) g[x].push_back({z, y});

    priority_queue<pii, V<pii>, greater<pii>> pq; pq.push({0, 1});
    V<int> dis(n + 1, INF); dis[1] = 0;
    V<bool> vis(n + 1); // vis[1] = 1;
    while (sz(pq)) {
        auto [w1, u] = pq.top();
        pq.pop();

        if (vis[u]) continue;
        vis[u] = 1;

        for (auto& [w2, v] : g[u]) {
            if (w1 + w2 < dis[v]) {
                dis[v] = w1 + w2;
                pq.push({dis[v], v});
            }
        }
    }
    rep(i, 1, n + 1) cout << dis[i] << " ";
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
