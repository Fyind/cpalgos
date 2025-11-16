void dfs(int x) {
    dp[x][1][1] = s[x]; // 第一个点是自己
    // x: x  前 i个儿子(自己是1)选 j 个   f[x][i][j] = max(f[x][i-1][j-k] + g[son][all][k]) // 这个节点选k个  f[1][1] = s[x] 
    for (int i = 2;i <= sz(G[x])+1; ++i) {
        int v = G[x][i-2];
        dfs(v);
        for (int j = 1;j <= m; ++j) {
            for (int k = 0;k < j; ++k) {
                dp[x][i][j] = max(dp[x][i][j], dp[x][i-1][j-k] + dp[v][sz(G[v]) + 1][k]);
            }
        }
    }
}