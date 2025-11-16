vector<int> ring;
vector<int> st = {0};
int vis[maxn];
vector<int> G[maxn];
 
bool dfs(int x) {
    vis[x] = -1;
    st.push_back(x);
    for (auto v : G[x]) {
        if (vis[v] == -1 && v != st[sz(st)-2]) {
            while (st.back() != v) {
                ring.push_back(st.back());
                st.pop_back();
            }
            ring.push_back(v);
            return true;
        }
        else if (!vis[v] && dfs(v)) return true;
    }
    st.pop_back();
    vis[x] = 1;
    return false;
}
// main
for (int i = 1;i <= n; ++i) {
    st = {0};
    if (ring.empty()) dfs(i);
}
if (ring.empty()) {
    cout << "IMPOSSIBLE\n";
    return 0;
}