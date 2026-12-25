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
    V<pii> times(n); for (auto& [y, x] : times) cin >> x >> y;

    sort(all(times));
    int ans = 0, cur_id = 0;
    multiset<pii> ms;
    for (int i = 0; i < n; i++) {
        auto& [end, start] = times[i];

        auto it = ms.begin();
        if (it == ms.end()) {
            ms.insert({end, cur_id++});
            ans++;
            dbg(end, cur_id - 1);
        } else {
            auto [end_time, id] = *it;
            if (end_time < start) {
                ms.erase(it);
                ms.insert({end, id});
                ans++;
                dbg(end, id);
            } else if (cur_id < m) {
                ms.insert({end, cur_id++});
                ans++;
                dbg(end, cur_id - 1);
            }
        }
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
