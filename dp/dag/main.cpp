ll n, m, dp[maxn], book[maxn];
vector<pair<int, ll>> G[maxn];
ll dfs(int x, int t) {
    if (book[x]) return dp[x];
    if (x == t) return 0;
    dp[x] = -oo;
    for (auto v : G[x]) {
        dp[x] = max(dp[x], dfs(v.first, t) + v.second);
    }
    book[x] = 1;
    return dp[x];
}
ll DAG(vector<pair<int, ll>>* G, int s, int t) {
    fill(book+1, book+n+1, 0); 
    ll ret = dfs(s, t);
    return ret >= 0 ? ret : -1;
}
//    cout << DAG(G, 1, n) << endl;