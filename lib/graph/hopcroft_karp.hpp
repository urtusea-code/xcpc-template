struct hopcroft_karp {
    static constexpr int INF = 1e9;
    vector<int> ml, mr, dis;

    int match(int nl, int nr, const auto& G) {
        ml.assign(nl + 1, 0);
        mr.assign(nr + 1, 0);
        const auto bfs = [&]() -> bool {
            dis.assign(nl + 1, INF);
            vector<int> q;
            for (int i = 1; i <= nl; i++)
                if (!ml[i]) dis[i] = 0, q.push_back(i);
            for (int i = 0; i < q.size(); i++) {
                int u = q[i];
                if (dis[u] >= dis[0]) break;
                for (auto v : G[u]) {
                    int w = mr[v];
                    if (dis[w] == INF) {
                        dis[w] = dis[u] + 1;
                        if (w) q.push_back(w);
                    }
                }
            }
            return dis[0] != INF;
        };
        const auto dfs = [&](auto&& self, int u) -> bool {
            int d = dis[u];
            dis[u] = INF;
            for (auto v : G[u]) {
                int w = mr[v];
                if (dis[w] == d + 1 && (!w || self(self, w))) {
                    ml[u] = v;
                    mr[v] = u;
                    return true;
                }
            }
            return false;
        };
        int res = 0;
        while (bfs()) {
            for (int i = 1; i <= nl; i++)
                if (!ml[i]) res += dfs(dfs, i);
        }
        return res;
    }
    auto min_vertex_cover(int nl, int nr, const auto& G) {      // 最小点覆盖
        vector<int> l, r;
        for (int i = 1; i <= nl; i++)
            if (dis[i] == INF) l.push_back(i);
        for (int i = 1; i <= nr; i++)
            if (dis[mr[i]] != INF) r.push_back(i);
        return pair{l, r};
    }
    auto max_independent_set(int nl, int nr, const auto& G) {   // 最大独立集
        vector<int> l, r;
        for (int i = 1; i <= nl; i++)
            if (dis[i] != INF) l.push_back(i);
        for (int i = 1; i <= nr; i++)
            if (dis[mr[i]] == INF) r.push_back(i);
        return pair{l, r};
    }
    auto min_edge_cover(int nl, int nr, const auto& G) {        // 最小边覆盖
        vector<int> covered(nr + 1);
        vector< pair<int, int> > edges;
        for (int u = 1; u <= nl; u++) {
            if (ml[u]) {
                edges.emplace_back(u, ml[u]);
                covered[ml[u]] = 1;
            } else if (!G[u].empty()) {
                edges.emplace_back(u, G[u][0]);
                covered[G[u][0]] = 1;
            } else return vector< pair<int, int> >{};
        }
        for (int u = 1; u <= nl; u++) {
            for (auto v : G[u]) {
                if (!covered[v]) {
                    edges.emplace_back(u, v);
                    covered[v] = 1;
                }
            }
        }
        for (int u = 1; u <= nr; u++)
            if (!covered[u]) return vector< pair<int, int> >{};
        return edges;
    }
    vector<int> reach_r(int nl, int nr, const auto& G) {        // 辅助函数
        vector< vector<int> > rG(nr + 1);
        vector<int> vis(nr + 1);
        vector<int> q;
        for (int u = 1; u <= nl; u++)
            for (int v : G[u]) rG[v].push_back(u);
        for (int u = 1; u <= nr; u++)
            if (!mr[u]) vis[u] = 1, q.push_back(u);
        for (int i = 0; i < q.size(); i++) {
            int v = q[i];
            for (auto u : rG[v]) {
                int w = ml[u];
                if (w && !vis[w]) {
                    vis[w] = 1;
                    q.push_back(w);
                }
            }
        }
        return vis;
    }
    auto must_vertices(int nl, int nr, const auto& G) {         // 最大匹配必经点
        auto vis_r = reach_r(nl, nr, G);
        vector<int> l, r;
        for (int i = 1; i <= nl; i++) if (dis[i] == INF) l.push_back(i);
        for (int i = 1; i <= nr; i++) if (!vis_r[i]) r.push_back(i);
        return pair{l, r};
    }
    auto must_edges(int nl, int nr, const auto& G) {            // 最大匹配必经边
        auto vis_r = reach_r(nl, nr, G);
        vector<int> dfn(nl + 1), low(nl + 1), scc(nl + 1);
        vector<int> scc_siz(1, 0), stk;
        int timer = 0;
        auto tarjan = [&](auto&& self, int u) -> void {
            dfn[u] = low[u] = ++timer;
            stk.push_back(u);
            for (int v : G[u]) {
                if (v == ml[u]) continue;
                int w = mr[v];
                if (!w) continue;
                if (!dfn[w]) {
                    self(self, w);
                    low[u] = min(low[u], low[w]);
                } else if (!scc[w]) {
                    low[u] = min(low[u], dfn[w]);
                }
            }
            if (low[u] == dfn[u]) {
                int id = scc_siz.size();
                scc_siz.push_back(0);
                while (true) {
                    int v = stk.back();
                    stk.pop_back();
                    scc[v] = id;
                    scc_siz[id]++;
                    if (v == u) break;
                }
            }
        };
        for (int u = 1; u <= nl; u++)
            if (ml[u] && !dfn[u]) tarjan(tarjan, u);
        vector< pair<int, int> > edges;
        for (int u = 1; u <= nl; u++)
            if (ml[u] && dis[u] == INF && !vis_r[ml[u]] && scc_siz[scc[u]] == 1)
                edges.emplace_back(u, ml[u]);
        return edges;
    }
};