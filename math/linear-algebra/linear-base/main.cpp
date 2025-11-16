for (int i = 1;i <= n; ++i) {
    ll x = A[i];
    for (int k = 50;k >= 0; --k) if (x>>k & 1) {
        if (!B[k]) B[k] = x;
        x ^= B[k];
    }
}