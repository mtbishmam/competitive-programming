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
    int find(int u) { return par[u] == -1 ? u : par[u] = find(par[u]); }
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

void solve(int cs) {
    int n, m, s, d;
    cin >> n >> m >> s >> d;
    using ob = array<int, 3>;
    V<ob> edges(m);
    for (auto& [w, u, v] : edges) cin >> u;
    for (auto& [w, u, v] : edges) cin >> v;
    for (auto& [w, u, v] : edges) cin >> w;

    sort(all(edges));
    auto chk = [&](int k) -> bool {
        DSU ds(n + 1);
        for (auto& [w, u, v] : edges) {
            if (w <= k) continue;
            ds.merge(u, v);
        }
        return ds.find(s) != ds.find(d);
    };

    int l = 0, r = 1e18, ans = 0;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (chk(mid)) r = mid - 1, ans = mid;
        else l = mid + 1;
    }
    cout << ans << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    // #ifdef DeBuG
    cin >> tc;
    // #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
