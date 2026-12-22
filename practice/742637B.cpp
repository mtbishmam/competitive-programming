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
    vi par, size;
    DSU(int n) : n(n), par(n, -1), size(n, 1) {}
    int find(int u) { return (par[u] == -1 ? u : par[u] = find(par[u])); }
    int merge(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return 0;
        if (size[b] > size[a]) swap(a, b);
        par[b] = a;
        size[a] += size[b];
        return 1;
    }
};

void solve(int cs) {
    int n, m; cin >> n >> m;
    using ob = array<int, 3>;
    V<ob> edges(m); for (auto& [w, u, v] : edges) cin >> u >> v >> w;

    int total = 0;
    DSU ds(n + 1);
    sort(all(edges));
    for (auto& [w, u, v] : edges) {
        if (ds.merge(u, v)) total += w;
    }
    cout << total << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
