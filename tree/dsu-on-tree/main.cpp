vector<int> G[maxn];
int num[maxn], son[maxn], hs;

void calc(int x, int fa, int op) { // op = -1: reverse
    // do sth.
    for (auto v : G[x]) if (v != fa && v != hs) {
        calc(v, x, op);
    }
}

void dsut(int x, int fa, int kp) {
    for (auto v : G[x]) if (v != fa && v != son[x]) {
        dsut(v, x, 0);
    }
    if (son[x]) dsut(son[x], x, 1), vis[son[x]] = true, hs = son[x];
    calc(x, fa, 1);
    ans[x] = res; // count answer
    hs = 0;
    if (!kp) calc(x, fa, -1); // init variables
}
void dfs1(int x, int fa) {
    num[x] = 1;
    for (auto v : G[x]) if (v != fa) {
        dfs1(v, x); num[x] += num[v];
        if (!son[x] || num[v] > num[son[x]]) son[x] = v;
    }
}