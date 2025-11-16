ll fpow(ll a, ll n) {
    a %= MOD;
    ll ret = 1;
    for (; n; n >>= 1, a = mul(a, a) )
    	if (n & 1) ret = mul(ret, a);
    return ret;
}

ll inv(ll x) {
    return fpow(x, MOD-2);
}

Mat Inv(Mat& a) { // 需要费尔马求逆元，求和支持减法
    if (a.n != a.m) return Mat(0); // 无效
    Mat B(a.n,a.n*2);
    for (int i = 0;i < a.n; ++i) {
        for (int j = 0;j < a.n; ++j) {
            B.A[i][j] = a.A[i][j];
        }
        B.A[i][i+a.n] = 1;
    }
    for (int k = 0;k < a.n; ++k) {
        int row = k;
        while (row < a.n && !B.A[row][k]) row++;
        if (row >= a.n) return Mat(0);
        swap(B.A[row], B.A[k]);
        ll iv = inv(B.A[k][k]);
        for (int j = 0;j < a.n*2; ++j) {
            B.A[k][j] = mul(B.A[k][j], iv);
        }
        for (int i = 0;i < a.n; ++i) if (k != i) {
            ll v = B.A[i][k];
            for (int j = 0;j < a.n*2; ++j) {
                B.A[i][j] = add(B.A[i][j], -mul(v,B.A[k][j]));
            }
        }
    }
    Mat ret(a.n,a.n);
    for (int i = 0;i < a.n; ++i) {
        for (int j = 0;j < a.n; ++j) {
            ret.A[i][j] = B.A[i][j+a.n];
        }
    }
    return ret;
}