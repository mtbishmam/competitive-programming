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
    int x, y, x2, y2; cin >> x >> y >> x2 >> y2;

    queue<pii> q; q.push({x, y});
    V<V<int>> dis(n + 1, V<int>(n + 1, -1)); dis[x][y] = 0;
    auto valid = [&](int x, int y) { return 1 <= x && x <= n && 1 <= y && y <= n; };
    while (sz(q)) {
        auto [x, y] = q.front();
        q.pop();

        for (int dx = -2; dx <= 2; dx++) {
            for (int dy = -2; dy <= 2; dy++) {
                if (abs(dx * dy) != 2) continue;
                int nx = x + dx, ny = y + dy;
                if (!valid(nx, ny)) continue;
                if (dis[nx][ny] == -1 || dis[x][y] + 1 < dis[nx][ny]) {
                    dis[nx][ny] = dis[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
    }
    cout << dis[x2][y2] << endl;
}
signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int tc = 1;
    #ifdef DeBuG
    cin >> tc;
    #endif
    for (int cs = 1; cs <= tc; cs++) solve(cs);
}
