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
        if (a == b) return size[a];
        if (size[b] > size[a]) swap(a, b);
        par[b] = a;
        size[a] += size[b];
        return size[a];
    }
    // auto find = [&](this auto&& f, int u) { return (par[u] == -1 ? u : par[u] = f(par[u])); };
};

void solve(int cs) {
    int n, m; cin >> n >> m;
    V<pii> edges(m); for (auto& [u, v] : edges) cin >> u >> v;

    DSU ds(n + 1);
    for (auto [u, v] : edges) {
        cout << ds.merge(u, v) << endl;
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
