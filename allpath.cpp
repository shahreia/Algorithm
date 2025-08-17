#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (ll)4e15; // large enough to avoid overflow on additions

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    // Input: n = number of vertices, m = number of edges
    // Then m lines: u v w  (1-based vertices; directed edge u->v with weight w)
    cin >> n >> m;

    vector<vector<ll>> dist(n+1, vector<ll>(n+1, INF));
    vector<vector<int>> nxt(n+1, vector<int>(n+1, -1));
    
    for (int i = 1; i <= n; ++i) {
        dist[i][i] = 0;
        nxt[i][i] = i;
    }

    for (int i = 0; i < m; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        if (w < dist[u][v]) { // in case of multi-edge, keep smallest weight
            dist[u][v] = w;
            nxt[u][v] = v;
        }
    }


    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            if (dist[i][k] == INF) continue;
            for (int j = 1; j <= n; ++j) {
                if (dist[k][j] == INF) continue;
                ll nd = dist[i][k] + dist[k][j];
                if (nd < dist[i][j]) {
                    dist[i][j] = nd;
                    nxt[i][j] = nxt[i][k]; // next hop from i to reach j goes through k
                }
            }
        }
    }

    // detect negative cycles reachable between pairs:
    vector<int> negCycleNodes;
    for (int v = 1; v <= n; ++v) {
        if (dist[v][v] < 0) negCycleNodes.push_back(v);
    }

    if (!negCycleNodes.empty()) {
        cout << "Negative cycle detected reachable from these nodes:\n";
        for (int x : negCycleNodes) cout << x << ' ';
        cout << "\nNote: distances involving these nodes are unreliable.\n";
    }

    // helper to reconstruct path from u to v
    auto get_path = [&](int u, int v) {
        vector<int> path;
        if (nxt[u][v] == -1) return path; // empty => no path
        int cur = u;
        path.push_back(cur);
        while (cur != v) {
            cur = nxt[cur][v];
            if (cur == -1) { path.clear(); return path; }
            path.push_back(cur);
            // safety guard (shouldn't loop unless negative cycle corrupted nxt)
            if ((int)path.size() > n+5) { path.clear(); return path; }
        }
        return path;
    };

    // Output distances and example paths
    cout << "All-pairs shortest distances (INF = unreachable):\n";
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (dist[i][j] >= INF/2) cout << "INF";
            else cout << dist[i][j];
            if (j < n) cout << '\t';
        }
        cout << '\n';
    }

    cout << "\nExample path outputs (u -> v : path):\n";
    for (int u = 1; u <= n; ++u) {
        for (int v = 1; v <= n; ++v) {
            cout << u << " -> " << v << " : ";
            if (dist[u][v] >= INF/2) {
                cout << "no path\n";
            } else {
                auto p = get_path(u, v);
                if (p.empty()) cout << "no path (or corrupted by negative cycle)\n";
                else {
                    for (size_t k = 0; k < p.size(); ++k) {
                        if (k) cout << " -> ";
                        cout << p[k];
                    }
                    cout << '\n';
                }
            }
        }
    }

    return 0;
}
