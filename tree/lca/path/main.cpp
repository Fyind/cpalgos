struct LCA {
    typedef int T;
    int n;
    int logsize;
    vector<vector<pair<int, T>>> G;
    vector<int> dep;
    vector<vector<int>> p;
    vector<vector<T>> l;

    T addt(T a, T b) {
        return max(a, b);
    }
    T zero = 0;

    LCA(vector<vector<pair<int, T>>>& tG, int s) {
        G = tG;  logsize = 1 + (int)log2(G.size()+1);
        n = sz(tG)-1;
        p = vector<vector<int>>(G.size(), vector<int>(logsize));
        l = vector<vector<T>>(G.size(), vector<T>(logsize));
        dep = vector<int>(G.size());
        dep[s] = 1; dfs(s);
        for (int j = 1;j < logsize; ++j) {
            for (int i = 1;i <= n; ++i) if (p[i][j-1]) {
                p[i][j] = p[p[i][j-1]][j-1];
                if (p[i][j]) l[i][j] = addt(l[i][j-1], l[p[i][j-1]][j-1]);
            }
        }
    }

    void dfs(int x) {
        for (auto [v, len] : G[x]) {
            if (v != p[x][0]) { 
                dep[v] = dep[x] + 1;
                p[v][0] = x; l[v][0] = len;
                dfs(v); 
            }
        }
    }

    pair<int, T> query(int x, int y) {
        if (dep[x] < dep[y]) swap(x, y); // let depx >= depy 
        T ret = zero;
        for (int j = logsize-1; j >= 0; --j) {
            if (dep[p[x][j]] >= dep[y]) { ret = addt(ret, l[x][j]); x = p[x][j]; }
        }
        if (x == y) return {x, ret};
        for (int j = logsize-1; j >= 0; --j){
            if (p[x][j] != p[y][j]) { 
                ret = addt(ret, addt(l[x][j], l[y][j]));
                x = p[x][j]; y = p[y][j];
            }
        }
        return {p[x][0], addt(ret, addt(l[x][0], l[y][0]))};
    }
};