int dep[maxn], fa[maxn], num[maxn], top[maxn], ind[maxn], son[maxn], way[maxn], lfa[maxn];
struct Data {
    int len, x, y, lca;
    bool operator<(const Data& x) const {
        return len > x.len;
    }
}A[maxn];

inline void dfs1(int x) {
    num[x] = 1;
    for (int e = head[x]; e; e = nxt[e]) if (to[e] != fa[x]) {
        int v = to[e];
        fa[v] = x; lfa[v] = lto[e];
        dep[v] = dep[x] + 1;
        dfs1(v);
        num[x] += num[v];
        if (num[v] > num[son[x]]) son[x] = v;
    }
}

inline void dfs2(int x, int topf) {
    top[x] = topf;
    if (x != topf) way[x] = way[fa[x]] + lfa[x];
    if (!son[x]) return;
    dfs2(son[x], topf);
    for (int e = head[x]; e; e = nxt[e]) if (to[e] != fa[x] && to[e] != son[x]) {
        dfs2(to[e], to[e]);
    }
}

inline pii lca(int x, int y) {
    int ret = 0;
    while (top[x] != top[y]) {
        if (dep[top[x]] < dep[top[y]]) swap(x, y);
        ret += way[x] + lfa[top[x]];
        x = fa[top[x]];
    }
    if (dep[x] > dep[y]) swap(x, y);
    return {ret + way[y] - way[x], x};
}