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
    V<pii> times(n);
    for (auto& [y, x] : times) cin >> x >> y;

    int cur = -1;
    sort(all(times)); V<pii> ans;
    for (int i = 0; i < n; i++) {
        auto& [e, s] = times[i];
        if (cur < s) cur = e, ans.push_back({s, e});
    }
    cout << sz(ans) << endl;
    for (auto& [x, y] : ans) cout << x << " " << y << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
