template <class line>
struct segment_tree {
    vector<line> data;

    segment_tree(int _n = 1) : data(4 << __lg(_n), line{}) {}

    inline int lson(int p) { return p * 2 + 1; }
    inline int rson(int p) { return p * 2 + 2; }
    /*
        maintain for min: data[p](pos) > Line(pos)
        maintain for max: data[p](pos) < Line(pos)

        *注: 离散化 data[p](r) -> data[p](r - 1)
    */
    void push(int l, int r, line Line, int p = 0) {
        int m = (l + r) >> 1;
        if (data[p](m) > Line(m)) swap(data[p], Line);
        if (l + 1 == r) return;
        if (data[p](l) > Line(l)) push(l, m, Line, lson(p));
        if (data[p](r) > Line(r)) push(m, r, Line, rson(p));
    }
    void add(int l, int r, int L, int R, const line& Line, int p = 0) {
        if (R <= l || r <= L) return;
        if (L <= l && r <= R) return push(l, r, Line, p);
        int m = (l + r) >> 1;
        add(l, m, L, R, Line, lson(p));
        add(m, r, L, R, Line, rson(p));
    }
    auto ask_min(int l, int r, int u, int p = 0) {
        if (l + 1 == r) return data[p](u);
        int m = (l + r) >> 1;
        auto res = data[p](u);
        if (u < m) res = min(res, ask_min(l, m, u, lson(p)));
        else       res = min(res, ask_min(m, r, u, rson(p)));
        return res;
    }
    auto ask_max(int l, int r, int u, int p = 0) {
        if (l + 1 == r) return data[p](u);
        int m = (l + r) >> 1;
        auto res = data[p](u);
        if (u < m) res = max(res, ask_max(l, m, u, lson(p)));
        else       res = max(res, ask_max(m, r, u, rson(p)));
        return res;
    }
};

template <class T>
struct line {
    T k, b;
    line() {}
    T operator() (T x) { return k * x + b; }
};