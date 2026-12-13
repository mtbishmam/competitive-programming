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
    string s, t; cin >> s >> t;
    int n; cin >> n;
    V<string> a(n); for (auto& i : a) cin >> i;

    // V<int> block[4];
    // rep(i, 0, 4) {
    //     for (auto& ss : a) {
    //         block[i].push_back(ss[i] - '0');
    //     }
    //     sort(all(block[i]));
    //     block[i].erase(unique(all(block[i])), block[i].end());
    // }

    // int ans = 0;
    // for (int i = 0; i < 4; i++) {
    //     int cur = s[i] - '0', req = t[i] - '0';
    //     int mn = 10, c1 = 0, c2 = 0;
    //     while (cur != req) {
    //         cur = (cur + 1) % 10;
    //         c1++;
    //         auto it = lower_bound(all(block[i]), cur);
    //         if (it != block[i].end() && *it == cur) {
    //             c1 = -1;
    //             break;
    //         }
    //     }
    //     cur = s[i] - '0';
    //     while (req != cur) {
    //         req = (req + 1) % 10;
    //         c2++;
    //         auto it = lower_bound(all(block[i]), req);
    //         if (it != block[i].end() && *it == req) {
    //             c2 = -1;
    //             break;
    //         }
    //     }
    //     if (c1 != -1 && c2 != -1) mn = min(c1, c2);
    //     else if (c1 != -1) mn = c1;
    //     else if (c2 != -1) mn = c2;
    //     else {
    //         ans = -1;
    //         break;
    //     }
    //     ans += mn;
    // }
    // cout << ans << endl;

    sort(all(a));

    auto find = [](string& s) {
        V<string> ret;
        for (int i = 0; i < sz(s); i++) {
            char c = s[i];

            s[i] = (c == '0' ? '9' : c - 1);
            ret.push_back(s);

            s[i] = (c == '9' ? '0' : c + 1);
            ret.push_back(s);

            s[i] = c;
        }
        return ret;
    };

    queue<string> q; q.push(s);
    map<string, int> dis; dis[s] = 0;
    map<string, bool> vis; vis[s] = 1;
    while (sz(q)) {
        auto u = q.front();
        q.pop();

        for (auto& v : find(u)) {
            if (vis[v]) continue;
            auto it = lower_bound(all(a), v);
            if (it != a.end() && *it == v) continue;
            vis[v] = 1;
            dis[v] = dis[u] + 1;
            q.push(v);
        }
    }
    if (vis[t]) cout << dis[t] << endl;
    else cout << -1 << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
