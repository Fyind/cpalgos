struct Diameter {
    typedef ll T;

    vector<vector<pair<int, T>>> G;
    vector<T> d;
    vector<int> nxt;
    vector<int> path;
    
    int ans1, ans2;
    T ans, dep1, dep2;

    Diameter(vector<vector<pair<int,T>>> &tG) {
        G = tG;
        nxt = vector<int>(G.size());
        d = vector<T>(G.size());
        ans1 = 0; dep1 = -1; dfs1(1, 0, 0);
        ans2 = 0; dep2 = 0; ans = dfs2(ans1, 0);
        for (int u = ans1; u != 0; u = nxt[u]) path.push_back(u);
    }
    
    T length() {
        return ans;
    }

    vector<int>& getPath() {
        return path;
    }

    int getNode() {
        return path[ans/2];
    }

    void dfs1(int x, int fa, T dep) {
        if (dep1 < dep) { ans1 = x; dep1 = dep; }
        for (auto [v, len] : G[x]) if (v != fa) dfs1(v, x, dep + len);
    }

    T dfs2(int x, int fa) {
        d[x] = 0;
        for (auto [v, len] : G[x]) if (v != fa) {
            T td = dfs2(v, x);s
            if (td + len > d[x]) {
                d[x] = td + len;
                nxt[x] = v;
            }
        }
        return d[x];
    }
};