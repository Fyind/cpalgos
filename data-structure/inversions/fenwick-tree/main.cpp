struct fenwick_tree {
    int n; vector<ll> sumv;
    fenwick_tree(int n = 0) : n(n), sumv(n +1) {}
    #define lowbit(x) (x&-x) 
    void add(int x, ll k) { while(x<=n) sumv[x]+=k,x+=lowbit(x); }
    ll query(int x) { ll a = 0;while(x) a+=sumv[x],x-=lowbit(x); return a; }
};
typedef int Ti;
ll inversions(vector<Ti> A,int l,int r) {
    vector<Ti> B;
    for (int i = l; i <= r; ++i) {
        B.push_back(A[i]);
    }
    sort(B.begin(), B.end()); // 所有数据堆在B里
    int nm = unique(B.begin(), B.end()) - B.begin(); // 去重
    fenwick_tree tree(nm+1);
    for (int i = l;i <= r; ++i) 
        A[i] = lower_bound(B.begin(), B.begin()+nm, A[i]) - B.begin() + 1; // 原数组对应的值
    ll ans = 0;
    for (int i = l;i <= r; ++i) {
        ans += tree.query(nm+1) - tree.query(A[i]);
        tree.add(A[i], 1);
    }
    return ans;
}