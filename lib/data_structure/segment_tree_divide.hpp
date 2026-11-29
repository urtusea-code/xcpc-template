struct segment_tree {
    vector< vector<int> > data;

    segment_tree(int _n = 0) : data(4 << __lg(_n)) {}

    inline int lson(int p) { return p * 2 + 1; }
    inline int rson(int p) { return p * 2 + 2; }
    void add(int l, int r, int L, int R, int id, int p = 0) {
        if (R <= l || r <= L) return;
        if (L <= l && r <= R) return data[p].push_back(id);
        int m = (l + r) >> 1;
        add(l, m, L, R, id, lson(p));
        add(m, r, L, R, id, rson(p));
    }
    void dfs(int l, int r, auto&& add, auto&& del, auto&& call, int p = 0) {
        add(data[p]);
        if (l + 1 == r) {
            call(l);
        } else {
            int m = (l + r) >> 1;
            dfs(l, m, add, del, call, lson(p));
            dfs(m, r, add, del, call, rson(p));
        }
        del(data[p]);
    }
};