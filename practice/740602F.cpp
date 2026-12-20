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
    int n, m, s, d;
    cin >> n >> m >> s >> d;
    using ob = array<int, 3>;
    V<ob> edges(m);
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;

    V<V<pii>> g(n + 1);
    for (auto& [u, v, w] : edges) {
        g[u].push_back({w, v});
        g[v].push_back({w, u});
    }

    const int K = 2; // K-th shortest path

    V<V<int>> dis(n + 1);
    priority_queue<pii, V<pii>, greater<pii>> pq; pq.push({0, s});
    while (sz(pq)) {
        auto [w1, u] = pq.top();
        pq.pop();

        if (sz(dis[u]) == K) continue;
        if (sz(dis[u]) && dis[u].back() == w1) continue;
        dis[u].push_back(w1);

        for (auto& [w2, v] : g[u]) {
            if (sz(dis[v]) < K) pq.push({w1 + w2, v});
        }
    }
    if (sz(dis[d]) >= K) cout << dis[d][K-1] << endl;
    else cout << -1 << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
