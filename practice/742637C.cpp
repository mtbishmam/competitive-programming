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

struct DSU {
    int n;
    vi par, siz;
    DSU(int n) : n(n), par(n, -1), siz(n, 1) {}
    int find(int u) { return (par[u] == -1 ? u : par[u] = find(par[u])); }
    bool merge(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return 0;
        if (siz[b] > siz[a]) swap(a, b);
        par[b] = a;
        siz[a] += siz[b];
        return 1;
    }
    int size(int u) { return siz[find(u)]; }
};

const int INF = 1e18;
void solve(int cs) {
    int n, m; cin >> n >> m;
    using ob = array<int, 3>;
    V<ob> edges(m); for (auto& [w, u, v] : edges) cin >> u >> v >> w;

    int best = 0;
    DSU ds(n + 1);
    sort(all(edges)); vi taken(m);
    for (int i = 0; i < m; i++) {
        auto& [w, u, v] = edges[i];
        if (ds.merge(u, v)) best += w, taken[i] = 1;
    }

    vi best2;
    for (int i = 0; i < m; i++) {
        if (taken[i]) {
            int cur = 0;
            ds = DSU(n + 1);
            for (int j = 0; j < m; j++) {
                if (i == j) continue;
                auto& [w, u, v] = edges[j];
                if (ds.merge(u, v)) {
                    cur += w;
                }
            }
            if (ds.size(n) == n && cur > best) best2.push_back(cur);
        }
    }
    sort(all(best2));
    auto it = upper_bound(all(best2), best);
    cout << (it == best2.end() ? -1 : *it) << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
