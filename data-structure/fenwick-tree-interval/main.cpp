struct fenwick_tree {
    int n; vector<ll> c, b;
    fenwick_tree(int n = 0) : n(n), c(n+2), b(n+2) {}
    #define lowbit(x) (x&-x) 
    void add(int x, ll k) { int t = x-1; while(x <= n) c[x] += k, b[x] += k*t, x += lowbit(x); }
    void add(int x, int y, ll k) { add(x, k); add(y+1, -k); }
    // 点查询： query(x, c);
    ll query(int x, vector<ll>& cur) { ll a = 0; while(x) a += cur[x],x -= lowbit(x); return a; }
    ll querySum(int x) { return query(x, c)*x - query(x, b); }
    ll query(int x, int y) { return querySum(y) - querySum(x-1); }
};	