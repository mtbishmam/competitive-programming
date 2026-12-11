#include <bits/stdc++.h>
using namespace std;

void solve() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<int> parent(n + 1), remainingChildren(n + 1);
    for (int u = 2; u <= n; ++u) {
        cin >> parent[u];
        ++remainingChildren[parent[u]];
    }

    queue<int> q;
    for (int u = 1; u <= n; ++u) {
        if (remainingChildren[u] == 0) q.push(u);
    }

    // Distance in edges. Every node starts with itself uncovered.
    vector<int> dis(n + 1, 0);
    vector<int> ans;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        bool place = (u == 1 || dis[u] == k - 1);
        if (place) ans.push_back(u);
        if (u == 1) break;

        int p = parent[u];

        // A firework at u covers every remaining hole in its subtree.
        if (!place) {
            dis[p] = max(dis[p], dis[u] + 1);
        }

        // Even a fully covered child must report that it finished.
        if (--remainingChildren[p] == 0) q.push(p);
    }

    cout << ans.size() << '\n';
    for (int u : ans) cout << u << ' ';
    cout << '\n';
}

int main() {
    int t; cin >> t;
    while (t--) solve();
}