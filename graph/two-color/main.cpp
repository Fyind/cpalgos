vector<int> col[3];
int vis[maxn];
bool color2(int x, int c) {
    col[c].push_back(x);
    vis[x] = c;
    for (auto v : G[x]) {
        if (!vis[v] && !color2(v, 3 - c)) return false;
        else if (vis[v] == c) return false;
    }
    return true;
}