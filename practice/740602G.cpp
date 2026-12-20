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
    for (auto& [u, v, w] : edges) cin >> u >> v >> w;

    vi dis(n + 1, INF); dis[1] = 0;
    for (int i = 1; i <= n - 1; i++) {
        for (auto& [u, v, w] : edges) {
            dis[v] = min(dis[v], dis[u] + w);
        }
    }
    cout << dis[n] << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    // #ifdef DeBuG
    cin >> tc;
    // #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
