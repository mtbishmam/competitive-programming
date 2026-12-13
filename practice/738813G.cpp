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
    string s, t; cin >> s >> t;
    V<string> a(n); for (auto& i : a) cin >> i;

    if (s == t) {
        cout << "YES" << endl;
        return;
    }

    V<pair<pair<char, char>, int>> ap(n);
    rep(i, 0, n) {
        int id = 0;
        if (a[i] == s) id = 1;
        if (a[i] == t) id = 2;
        ap[i] = {{a[i].front(), a[i].back()}, id};
    }
    sort(all(ap));
    ap.erase(unique(all(ap)), ap.end());

    V<V<int>> g(sz(ap));
    rep(i, 0, sz(ap)) {
        rep(j, 0, sz(ap)) {
            if (i == j) continue;
            if (ap[i].first.second == ap[j].first.first) {
                g[i].push_back(j);
                // g[ap[i].second - 'A'].push_back(ap[j].first - 'A');
            }
        }
    }

    dbg(ap);

    int src = -1, des = -1;
    rep(i, 0, sz(ap)) {
        if (ap[i].first.first == s.front() && ap[i].first.second == s.back() && ap[i].second == 1) src = i;
        if (ap[i].first.first == t.front() && ap[i].first.second == t.back() && ap[i].second == 2) des = i;
    }
    dbg(src, des);

    V<bool> vis(sz(ap));
    auto dfs = [&](this auto&& f, int u) -> bool {
        vis[u] = 1;
        dbg(u);
        if (u == des) return 1;
        bool ret = 0;
        for (auto& v : g[u]) {
            if (!vis[v]) ret |= f(v);
        }
        return ret;
    };
    cout << (dfs(src) ? "YES" : "NO") << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
