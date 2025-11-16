ll c(int n, int k) {
    if (k < 0 || k > n) return 0;
    ll ret = 1;
    for (int i = n;i >= n-k+1; --i) {
        ret = mul(ret, i);
    }
    ret = mul(ret, rf[k]);
    return ret;
}