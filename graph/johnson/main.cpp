struct Johnson {
    int tot, n; 
    struct Node {
        int nxt, v; ll len;
    };
    vector<Node> edges;
    vector<int> head;
    vector<ll> h;
    vector<vector<ll>> d;

    Johnson(int tn) {
        n = tn, tot = 0;
        head = vector<int>(tn+2, -1);
        h = vector<ll>(tn+2);
        d = vector<vector<ll>>(n+2, vector<ll>(n+2, 1e18));
    }

    void addedge(int x, int y, ll val) {
        edges.push_back({head[x], y, val});
        head[x] = sz(edges)-1;
    }

    bool neg() {
        for (int i = 1;i <= n; ++i) {
            addedge(n+1, i, 0);
        }
        queue<int> Q;
        vector<bool> inq(n+2);
        vector<int> cnt(n+2); int s = n+1;
        Q.push(s); inq[s] = true; d[s][s] = 0;

        while(!Q.empty()) {
            int x = Q.front(); Q.pop();
            inq[x] = false;
            for (int i = head[x]; ~i; i = edges[i].nxt) {
                int v = edges[i].v; ll len = edges[i].len;
                if (d[s][v] > d[s][x] + len) {
                    d[s][v] = d[s][x] + len;
                    if (!inq[v]) { 
                        cnt[v]++; 
                        if (cnt[v] >= n+1) return true;
                        Q.push(v); inq[v] = true; 
                    }
                }
            }
        }
        for (int i = 1;i <= n; ++i) h[i] = d[s][i];
        return false;
    }

    bool calc() {
        if (neg()) return false;
        for (int i = 1;i <= n; ++i) 
            for (int j = head[i]; ~j ; j = edges[j].nxt) 
                edges[j].len += h[i] - h[edges[j].v];
    
        for (int s = 1;s <= n; ++s) {
            priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> Q;
            vector<bool> done(n+1);
            d[s][s] = 0;
            Q.push({d[s][s], s});
            while(!Q.empty()) {
                int x = Q.top().second; Q.pop();
                if (done[x]) continue; else done[x] = true;
                for (int i = head[x]; ~i; i = edges[i].nxt) {
                    int v = edges[i].v; ll len = edges[i].len;
                    if (d[s][v] > d[s][x] + len) {
                        d[s][v] = d[s][x] + len;
                        Q.push({d[s][v], v});
                    }
                }
            }
        }
        for (int i = 1;i <= n; ++i) 
            for (int j = 1;j <= n; ++j) {
                d[i][j] += h[j] - h[i];
            }
        return true;
    }
};