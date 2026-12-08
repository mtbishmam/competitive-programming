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
    vi a(n); for (auto& i : a) cin >> i;

    vi nxt(n, -1);
    V<V<int>> prev(n);
    for (int i = 0; i < n; i++) {
        int forw = i + a[i] + 1;
        nxt[i] = forw;
        int back = i - a[i];
        if (back >= 0) prev[back].push_back(i + 1);
    }
    vi dp(n + 1);
    dp[n] = 1;
    for (int i = n - 1; i >= 0; i--) {
        if (nxt[i] <= n) dp[i] |= dp[nxt[i]];
        for (auto& nx : prev[i]) dp[i] |= dp[nx];
    }
    cout << (dp[0] ? "YES" : "NO") << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    // #ifdef DeBuG
    cin >> tc;
    // #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
