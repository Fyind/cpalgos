vector<int> G[maxn];
int col[maxn];
bool dfs(int x,int c) {
    col[x] = c;
    for (auto v : G[x]) {
        if (col[v] && col[v] != 3 - c) return false;
        if (!col[v] && !dfs(v, 3 - c)) return false;
    }
    return true;
}
// main
int ok = 1;
for (int i = 1;i <= n; ++i) {
    if (!col[i] && !dfs(i, 1)) {
        ok = 0;
        break;
    }
}