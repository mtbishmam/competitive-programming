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
    int n, m; cin >> n >> m;
    V<pii> edges(m); for (auto& [x, y] : edges) cin >> x >> y;

    V<int> in(n + 1);
    V<V<int>> g(n + 1);
    for (auto& [x, y] : edges) in[y]++, g[x].push_back(y);

    queue<int> q;
    rep(i, 1, n + 1) if (in[i] == 0) q.push(i);

    vi ans;
    while(sz(q)) {
        int u = q.front();
        q.pop();

        ans.push_back(u);
        for (auto& v : g[u]) {
            in[v]--;
            if (in[v] == 0) q.push(v);
        }
    }
    if (sz(ans) != n) cout << -1;
    else for (auto& i : ans) cout << i << " ";
    cout << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    // #ifdef DeBuG
    cin >> tc;
    // #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
