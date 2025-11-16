void dsut(int x, int fa, int kp) {
    for (auto v : G[x]) if (v != fa && v != son[x]) dsut(v, x, 0);
    if (son[x]) dsut(son[x], x, 1), hs = son[x];
    lca = x;

    res = 0;
    for (auto v : G[x]) if (v != fa && v != hs && !vis[v]) {
        getres(v, x); // calculate answer
        calc(v, x); // add sum of children
    }
    if (cnt[sum[x] ^ A[lca]]) res = 1; // add lca sum
    cnt[sum[x]]++;

    if (res) ans++, vis[x] = 1;
    hs = 0;
    if (!kp || vis[x]) cnt.clear();
}