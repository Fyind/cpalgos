struct Match {
    // matching in O(|V| * |E|)
    int n, m, cnt;
    vector<vector<int>> G;
    vector<int> matched, vis;
    Match(int n, int m) : n(n), m(m), G(n+1) {}

    void addedge(int x, int y) {
        G[x].push_back(y);
    }

    bool dfs(int x) {
        for (auto v : G[x]) if (!vis[v]) {
            vis[v] = 1;
            if (!matched[v] || dfs(matched[v])) { 
                matched[v] = x; 
                return true;
            }
        }
        return false;
    }

    int calc() {
        cnt = 0;
        matched.assign(m+1, 0);
        for (int i = 1;i <= n; ++i) {
            vis.assign(m+1, 0);
            if (dfs(i)) cnt++;
        }
        return cnt;
    }
};