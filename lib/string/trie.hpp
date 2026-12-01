template <int N>
struct trie {
    // clear: trie.cls( trie.lst = 0 );
    int son[N][26], cnt[N], lst;

    int nxt(int& p) {
        if (!p) cls(p = ++lst);
        return p;
    }
    void cls(int u) {
        memset(son[u], 0, sizeof(son[u]));
        cnt[u] = 0;
    }
    void add(string_view s) {
        int u = 0;
        for (auto c : s) cnt[ u = nxt(son[u][c - 'a']) ]++;
    }
    void del(string_view s) {
        int u = 0;
        for (auto c : s) cnt[ u = nxt(son[u][c - 'a']) ]--;
    }
};