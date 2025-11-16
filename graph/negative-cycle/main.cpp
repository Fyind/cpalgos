vector<int> negCycle(int n) {
    vector<ll> d(n+1, 1e18), p(n+1);
    d[1] = 0; int y = -1;
    for (int i = 1;i <= n; ++i) {
        y = -1;
        for (int x = 1;x <= n; ++x) for (auto [v, len] : G[x]) 
            if (d[v] > d[x] + len) 
                d[v] = d[x] + len, p[v] = x, y = v;
    }
    if (y == -1) return {};
    for (int i = 1;i <= n; ++i) y = p[y];
    vector<int> ret;
    for (int v = y; v != y || ret.empty(); v = p[v]) ret.push_back(v);
    reverse(ret.begin(),ret.end());
    return ret;
}

struct SPFA {
    int n, m; 
    struct Node {
        int v; ll len;
    };
    vector<vector<Node>> G;
    vector<ll> d;

    SPFA(int n, int m) : n(n), m(m), G(n+1) {}

    void addedge(int x, int y, ll val) {
        G[x].push_back({y, val});
    }

    bool calc(int s) {
        queue<int> Q;
        vector<bool> inq(n+1);
        vector<int> cnt(n+1);
        d = vector<ll>(n+1, 1e18);
        Q.push(s); inq[s] = true; d[s] = 0;

        while(!Q.empty()) {
            int x = Q.front(); Q.pop();
            inq[x] = false;
            for (auto [v, len] : G[x]) {
                if (d[v] > d[x] + len) {
                    d[v] = d[x] + len;
                    if (!inq[v]) { 
                        cnt[v]++; 
                        if (cnt[v] >= n) return false;
                        Q.push(v); inq[v] = true; 
                    }
                }
            }
        }
        return true;
    }
};