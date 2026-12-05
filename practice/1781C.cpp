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
const int MOD = 998244353;
void solve(int cs) {
    int n; cin >> n;
    string s; cin >> s;

    vi freqs;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            freqs.push_back(n / i);
            if (i != n / i) freqs.push_back(i);
        }
    }
    const int A = 26;
    map<int, int> mp;
    rep(i, 0, n) mp[s[i]]++;
    V<pii> cnts; rep(i, 0, A) cnts.push_back({mp['a' + i], 'a' + i});
    sort(all(cnts)); reverse(all(cnts));

    int ans = n + 1, bfreq, grps;
    for (auto& freq : freqs) {
        int chars = n / freq;
        if (chars > A) continue;
        int cur = 0;
        rep(i, 0, chars) cur += max((int)0, cnts[i].first - freq);
        rep(i, chars, A) cur += cnts[i].first;
        if (cur < ans) {
            ans = cur;
            bfreq = freq;
            grps = chars;
        }
    }
    map<int, int> fixed;
    rep(i, 0, grps) fixed[cnts[i].second] = 1;
    vi pos;
    rep(i, 0, n) {
        if (fixed[s[i]]) {
            if (mp[s[i]] > bfreq) {
                pos.push_back(i);
                mp[s[i]]--;
            }
        } else pos.push_back(i), mp[s[i]]--;
    }
    rep(i, 0, A) if (fixed['a' + i]) {
        while (mp['a' + i] < bfreq) {
            s[pos.back()] = 'a' + i;
            pos.pop_back();
            mp['a' + i]++;
        }
    }
    cout << ans << endl;
    cout << s << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    // #ifdef DeBuG
    cin >> tc;
    // #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
