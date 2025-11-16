struct KM {
    typedef long long T;
    const T oo = 1e18;

    int n;
    vector<vector<T>> G;
    vector<int> matched, pre;
    vector<T> slack, ex, ey;
    vector<bool> vis;
 
    KM(int n) : n(n), G(n+1,vector<T>(n+1, -oo)) {}

    void addedge(int x, int y, T z) { G[x][y] = z; }
    void match(int u) {	
        int x, y = 0, yy = 0; T delta = oo;
        pre.assign(n+1, 0); slack.assign(n+1, oo);
        matched[y] = u;

        while(matched[y] != -1) {	
            x = matched[y]; delta = oo; vis[y] = 1;
            for(int i = 1;i <= n; ++i) if (!vis[i]) {	
                
                if (slack[i] > ex[x] + ey[i] - G[x][i]) {	
                    slack[i] = ex[x] + ey[i] - G[x][i];
                    pre[i] = y;
                }
                if(slack[i] < delta) delta = slack[i], yy = i;
            }

            for(int i = 0;i <= n; ++i) {	
                if(vis[i]) ex[matched[i]] -= delta, ey[i] += delta;
                else slack[i] -= delta;
            }
            y = yy;
        }
        while(y) matched[y] = matched[pre[y]], y=pre[y];
    }

    T calc() {	
        matched.assign(n+1,-1);
        ex.assign(n+1, 0); ey.assign(n+1, 0);
        for(int i = 1;i <= n; ++i) vis.assign(n+1, 0), match(i);
        T res = 0;
        for(int i = 1;i <= n; ++i)
            if(matched[i] != -1) res += G[matched[i]][i];
        return res;
    }

};