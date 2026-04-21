#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

struct Edge {
    int to, cap, rev;
};

vector<vector<Edge>> adj;
vector<vector<Edge>> adj_orig;
vector<int> level;
vector<int> iter;

void add_edge(vector<vector<Edge>>& g, int from, int to, int cap) {
    g[from].push_back((Edge){to, cap, (int)g[to].size()});
    g[to].push_back((Edge){from, cap, (int)g[from].size() - 1});
}

bool bfs(int s, int t) {
    fill(level.begin(), level.end(), -1);
    level[s] = 0;
    queue<int> que;
    que.push(s);
    while (!que.empty()) {
        int v = que.front();
        que.pop();
        for (auto &e : adj[v]) {
            if (e.cap > 0 && level[e.to] < 0) {
                level[e.to] = level[v] + 1;
                que.push(e.to);
            }
        }
    }
    return level[t] != -1;
}

int dfs(int v, int t, int f) {
    if (v == t) return f;
    for (int &i = iter[v]; i < (int)adj[v].size(); ++i) {
        Edge &e = adj[v][i];
        if (e.cap > 0 && level[v] < level[e.to]) {
            int d = dfs(e.to, t, min(f, e.cap));
            if (d > 0) {
                e.cap -= d;
                adj[e.to][e.rev].cap += d;
                return d;
            }
        }
    }
    return 0;
}

int max_flow(int s, int t, int n) {
    int flow = 0;
    while (bfs(s, t)) {
        fill(iter.begin(), iter.end(), 0);
        int f;
        while ((f = dfs(s, t, INF)) > 0) {
            flow += f;
        }
    }
    return flow;
}

struct GHEdge {
    int u, v, w;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    if (!(cin >> n >> m)) return 0;

    adj.resize(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        add_edge(adj, u, v, 1);
    }

    vector<int> p(n + 1, 1);
    vector<GHEdge> gh_edges;

    level.resize(n + 1);
    iter.resize(n + 1);

    for (int i = 2; i <= n; ++i) {
        // Reset capacities
        for (int v = 1; v <= n; ++v) {
            for (auto &e : adj[v]) {
                e.cap = 1;
            }
        }

        int f = max_flow(i, p[i], n);
        gh_edges.push_back({i, p[i], f});

        // Find nodes reachable from i in residual graph
        vector<bool> reachable(n + 1, false);
        queue<int> que;
        que.push(i);
        reachable[i] = true;
        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (auto &e : adj[v]) {
                if (e.cap > 0 && !reachable[e.to]) {
                    reachable[e.to] = true;
                    que.push(e.to);
                }
            }
        }

        for (int j = i + 1; j <= n; ++j) {
            if (reachable[j] && p[j] == p[i]) {
                p[j] = i;
            }
        }
    }

    // Calculate sum of all-pairs max flows
    sort(gh_edges.begin(), gh_edges.end(), [](const GHEdge &a, const GHEdge &b) {
        return a.w > b.w;
    });

    vector<int> dsu_parent(n + 1);
    vector<long long> sz(n + 1, 1);
    for (int i = 1; i <= n; ++i) dsu_parent[i] = i;

    auto find = [&](auto self, int i) -> int {
        if (dsu_parent[i] == i) return i;
        return dsu_parent[i] = self(self, dsu_parent[i]);
    };

    long long total_flow = 0;
    for (auto &edge : gh_edges) {
        int root_u = find(find, edge.u);
        int root_v = find(find, edge.v);
        if (root_u != root_v) {
            total_flow += (long long)edge.w * sz[root_u] * sz[root_v];
            dsu_parent[root_u] = root_v;
            sz[root_v] += sz[root_u];
        }
    }

    cout << total_flow << endl;

    return 0;
}
