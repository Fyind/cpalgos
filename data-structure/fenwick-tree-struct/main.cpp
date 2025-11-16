struct fenwick_tree {
    int n; vector<ll> sumv;
    fenwick_tree(int n = 0) : n(n), sumv(n+1) {}
    #define lowbit(x) (x&-x) 
    void add(int x, ll k) { while(x<=n) sumv[x]+=k,x+=lowbit(x); }
    ll query(int x) { ll a = 0;while(x) a+=sumv[x],x-=lowbit(x); return a; }
    template<typename F> 
  	int lower_bound(F f, int limit) {
        ll sum = 0; int cur = 0;
        for (int i = log2(limit); i >= 0; --i) {
            if (cur + (1<<i) <= limit && f(sum + sumv[cur + (1<<i)])) {
                sum += sumv[cur + (1<<i)];
                cur += 1<<i;
            }
        }
        return cur;
    }
};