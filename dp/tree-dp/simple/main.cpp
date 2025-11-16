// 01状态dp：没有上司的舞会
void dfs(int x) {
    dp[x][0] = 0; dp[x][1] = r[x];
    for (auto v : G[x]) if (v != fa[x]) {
        dfs(v);
        dp[x][0] += max(dp[v][0],dp[v][1]);
        dp[x][1] += dp[v][0];
    }
}