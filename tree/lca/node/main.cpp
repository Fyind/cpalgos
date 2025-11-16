struct LCA {
    int n;
    int logsize;
    vector<vector<int>> G;
    vector<int> dep;
    vector<vector<int>> p;

    LCA(vector<vector<int>>& tG, int s) : G(tG) {
        logsize = 1 + (int)log2(G.size()+1);
        n = sz(tG)-1;
        p = vector<vector<int>>(G.size(), vector<int>(logsize));
        dep = vector<int>(G.size());
        dep[s] = 1; dfs(s);
        for (int j = 1;j < logsize; ++j) 
            for (int i = 1;i <= n; ++i) if (p[i][j-1]) 
                p[i][j] = p[p[i][j-1]][j-1];
    }

    void dfs(int x) {
        for (auto v : G[x]) if (v != p[x][0]) {
            dep[v] = dep[x] + 1;
            p[v][0] = x;
            dfs(v); 
        }
    }

    int query(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y); // let depx >= depy 
        for (int j = logsize-1; j >= 0; --j) 
            if (dep[p[x][j]] >= dep[y]) x = p[x][j]; 
        if (x == y) return x;
        for (int j = logsize-1; j >= 0; --j) if (p[x][j] != p[y][j]) 
            x = p[x][j], y = p[y][j];
        return p[x][0];
    }
};