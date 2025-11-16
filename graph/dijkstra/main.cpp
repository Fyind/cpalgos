struct Dijkstra {
    vector<vector<pair<int, ll>>> G;
    vector<ll> d;
    void addedge(int x, int y, ll val) { 
        if (sz(G) <= max(x,y)) {
            G.resize(max(x,y)+1);
            d.resize(max(x,y)+1);
        }
        G[x].push_back({y, val}); 
    }

    void calc(int s) {
        priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> Q;
        int n = sz(G)-1;
        vector<bool> done(n+1);
        d.assign(n+1, 1e18); d[s] = 0;
        Q.push({d[s], s});
        while(!Q.empty()) {
            int x = Q.top().second; Q.pop();
            if (done[x]) continue; else done[x] = true;
            for (auto [v, len] : G[x]) if (d[v] > d[x] + len) {
                d[v] = d[x] + len;
                Q.push({d[v], v});
            }
        }
    }
};