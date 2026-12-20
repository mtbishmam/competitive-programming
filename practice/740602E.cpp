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
    V<ob> edges(m);
    for (auto& [u, v, w] : edges) cin >> u;
    for (auto& [u, v, w] : edges) cin >> v;
    for (auto& [u, v, w] : edges) cin >> w;


    V<V<ob>> g(n + 1); int pcnt = 0;
    for (auto& [u, v, w] : edges) {
        g[u].push_back({w, v, w % 2});
    }

    // weight, node, parity
    priority_queue<ob, V<ob>, greater<ob>> pq; pq.push({0, 1, 0});
    V<V<int>> dis(n + 1, vi(2, INF)); dis[1][0] = 0;
    while (sz(pq)) {
        auto [w1, u, p1] = pq.top();
        pq.pop();

        if (dis[u][p1] != w1) continue;

        for (auto& [w2, v, p2] : g[u]) {
            if (w1 + w2 < dis[v][p2]) {
                if (!w1 || p1 % 2 != p2 % 2) {
                    dis[v][p2] = w1 + w2;
                    pq.push({dis[v][p2], v, p2 % 2});
                }
            }
        }
    }
    int mn = min(dis[n][0], dis[n][1]);
    cout << (mn == INF ? -1 : mn) << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
