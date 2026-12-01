template <int N>
struct acam {
    // clear: acam.cls( acam.lst = 0 );
    int son[N][26], fail[N], cnt[N], lst;

    int nxt(int& p) {
        if (!p) cls(p = ++lst);
        return p;
    }
    void cls(int u) {
        memset(son[u], 0, sizeof(son[u]));
        fail[u] = 0;
        cnt[u] = 0;
    }
    void add(string_view s) {
        int u = 0;
        for (auto c : s) u = nxt(son[u][c - 'a']);
        cnt[u]++;
    }
    void run() {
        queue<int> q;
        for (int i = 0; i < 26; i++)
            if (son[0][i]) q.push(son[0][i]);
        for (; q.size(); q.pop()) {
            auto u = q.front();
            for (int i = 0, p = fail[u]; i < 26; i++) {
                if (son[u][i]) {
                    fail[ son[u][i] ] = son[p][i];
                    q.push(son[u][i]);
                } else {
                    son[u][i] = son[p][i];
                }
            }
        }
    }
};