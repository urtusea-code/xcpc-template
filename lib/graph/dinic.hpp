struct dinic {
    struct E {
        int v; i64 w;
        E(int _v, i64 _w) : v(_v), w(_w) {}
    };

    static constexpr i64 INF = 1e18;
    int n;
    vector<E> e;
    vector< vector<int> > h;
    vector<int> cur, dis;

    dinic(int _n) : n(_n), h(_n + 1) {}

    void add_edge(int u, int v, i64 w) {
        h[u].push_back(e.size());
        e.emplace_back(v, w);
        h[v].push_back(e.size());
        e.emplace_back(u, 0);
    }
    bool bfs(int s, int t) {
        dis.assign(n + 1, -1);
        queue<int> q;
        for (dis[s] = 0, q.push(s); !q.empty(); q.pop()) {
            auto u = q.front();
            for (auto it : h[u]) {
                auto [v, w] = e[it];
                if (w && dis[v] == -1) {
                    dis[v] = dis[u] + 1;
                    if (v == t) return true;
                    q.push(v);
                }
            }
        }
        return false;
    }
    i64 dfs(int u, int t, i64 f) {
        if (u == t) return f;
        auto r = f;
        for (int& i = cur[u]; i < h[u].size(); i++) {
            auto it = h[u][i];
            auto& [v, w] = e[it];
            auto& [u, rw] = e[it ^ 1];
            if (w && dis[v] == dis[u] + 1) {
                auto tmp = dfs(v, t, min(r, w));
                w -= tmp; rw += tmp;
                if (!(r -= tmp)) return f;
            }
        }
        return f - r;
    }
    i64 work(int s, int t) {
        i64 res = 0;
        while (bfs(s, t)) {
            cur.assign(n + 1, 0);
            res += dfs(s, t, INF);
        }
        return res;
    }
};