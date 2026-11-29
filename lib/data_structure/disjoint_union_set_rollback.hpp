struct DSU {
    vector<int> f;
    vector< pair<int, int> > stk;

    DSU(int _n = 0) : f(_n + 1, -1) { stk.reserve(_n); }

    int find(int u) {
        for (; f[u] >= 0; u = f[u]); return u;
    }
    bool merge(int u, int v) {
        u = find(u), v = find(v);
        if (u == v) return false;
        if (f[u] > f[v]) swap(u, v);
        stk.push_back({v, f[v]});
        f[u] += f[v], f[v] = u;
        return true;
    }
    void rollback(int t) {
        for (int i = stk.size(); i-- > t;) {
            auto [u, s] = stk[i];
            f[f[u]] -= s; f[u] = s; 
        }
        stk.resize(t);
    }
};