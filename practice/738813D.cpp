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

void solve(int cs) {
    int n; cin >> n;
    V<pii> edges(n - 1); for (auto& [x, y] : edges) cin >> x >> y;

    V<V<int>> g(n + 1);
    for (auto& [x, y] : edges) g[x].push_back(y), g[y].push_back(x);

    using ob = pair<int, pii>;
    auto dia = [&](int u) -> ob {
        vi dep(n + 1);
        auto dfs = [&](this auto&& f, int u, int p) -> void {
            for (auto& v : g[u]) {
                if (v == p) continue;
                dep[v] = dep[u] + 1;
                f(v, u);
            }
        }; dfs(u, -1);
        int v = u, mx = 0;
        for (int i = 1; i <= n; i++) {
            if (i == u) continue;
            if (dep[i] > mx) {
                mx = dep[i];
                v = i;
            }
        }
        return ob{mx, {u, v}};
    };
    auto ret = dia(1);
    ret = dia(ret.second.second);
    cout << ret.first << endl;
    cout << ret.second.first << " " << ret.second.second << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
