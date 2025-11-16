struct DSU {
    vector<int> fa, sz;
    int cnum; // connect area number
    DSU(int n) {
        fa = vector<int>(n+1, -1);
        sz = vector<int>(n+1, 1);
        cnum = n;
    }
    inline int num() { return cnum; }
    inline int size(int x) { return sz[find(x)]; }
    int find(int x) {
        if (-1 == fa[x]) return x;
        int k = find(fa[x]);
        fa[x] = k;
        return fa[x];
    }
    inline void connect(int x, int y) {
        int fax = find(x), fay = find(y);  
        if (fax == fay) return;
        cnum--; sz[fay] += sz[fax]; 
        fa[fax] = fay;
    }
};

struct MST {

    struct Node {
        int fr, to;
        ll len;
        bool operator<(const Node &x) const {
            return len < x.len;
        }
    };
    int n, mxn;

    vector<Node> edges;
    MST(int tn) {
        n = tn;
        mxn = 0;
    }

    inline void addedge(int a, int b, ll c) {
        edges.push_back({a, b, c});
        mxn = max(mxn, max(a, b));
    }

    ll calc() {
        int cnt = n - 1, i = 0;
        ll ans = 0;
        sort(edges.begin(), edges.end());
        DSU dsu(mxn);
        while (cnt > 0 && i < (int) edges.size()) {
            int a = dsu.find(edges[i].fr);
            int b = dsu.find(edges[i].to);
            if (a != b) {
                dsu.connect(a, b);
                cnt--; 
                ans += edges[i].len;
            }
            i++;
        }
        return cnt == 0 ? ans : -1; // -1: not connected
    }
};