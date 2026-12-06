#include "bits/stdc++.h"
using namespace std;

#ifndef DeBuG
#define dbg(...)
#define TT template <typename T
#endif

// #define int int64_t
#define endl '\n'
#define sz(x) (int) (x).size()
#define all(x) begin(x), end(x)
#define rep(i,a,b) for(int i=a; i<(b); ++i)
TT> using V = vector<T>; using vi = V<int>;
using ll = long long; using pii=pair<int,int>;
const int MOD = 998244353;
void solve(int cs) {
    int n, k; cin >> n >> k;
    string s, t; cin >> s >> t;

    V<char> chars;
    rep(i, 0, n) if (s[i] != t[i]) chars.push_back(s[i]);
    sort(all(chars));
    chars.erase(unique(all(chars)), chars.end());

    ll ans = 0; string ps = s; vi has(26);
    for (int mask = 0; mask < (1 << sz(chars)); mask++) {
        if (__builtin_popcount(mask) > k) continue;

        for (int i = 0; i < sz(chars); i++) if (mask & (1 << i)) has[chars[i] - 'a'] = 1;
        // for (int i = 0; i < n; i++) if (s[i] != t[i] && has[i]) {
        //     auto it = lower_bound(all(curst), s[i]);
        //     if (it != curst.end() && *it == s[i]) s[i] = t[i];
        // }

        // for (int i = 0; i < diff; i++)
        //     if (mask & (1 << i)) s[pos[i]] = t[pos[i]];

        ll cur = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] != t[i] && !has[s[i] - 'a']) continue;
            int j = i;
            while (j < n && (s[j] == t[j] || has[s[j] - 'a'])) j++;
            int len = j - i;
            cur += (len * (len + 1ll)) / 2;
            i = j;
        }
        ans = max(ans, cur);
        for (int i = 0; i < sz(chars); i++) if (mask & (1 << i)) has[chars[i] - 'a'] = 0;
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
