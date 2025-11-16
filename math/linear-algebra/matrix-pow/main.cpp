const ll MOD = 1e9 + 7;


struct Mat {
    int n, m;
    vector<vector<ll>> A;
    Mat(int n, int m, ll v=0) : n(n), m(m), A(n, vector<ll>(m, v)) {}
    Mat(int n=0) : n(n), m(n), A(n, vector<ll>(n)) {
        for (int i = 0;i < n; ++i) A[i][i] = 1;
    } 
    vector<ll>& operator[](const int k) {
        return A[k];
    }
    Mat T() {
        Mat ret(m, n);
        for (int i = 0;i < n; ++i) {
            for (int j = 0;j < m; ++j) {
                ret[j][i] = A[i][j];
            }
        }
        return ret;
    }
};

ostream& operator<<(ostream &os, Mat &x) {
    for (int i = 0;i < x.n; ++i) {
        for (int j = 0;j < x.m; ++j) {
            os << x.A[i][j] << " ";
        }
        if (i < x.n-1) os << endl;
    }
    return os;
}

istream& operator>>(istream &is, Mat &x) {
    for (int i = 0;i < x.n; ++i) 
        for (int j = 0;j < x.m; ++j) 
            is >> x.A[i][j];
    return is;
}


ll add(ll a, ll b) {
    if (b < 0) b = MOD + b%MOD;
    return (a + b) % MOD;
}

ll mul(ll a, ll b) {
    return (a * b) % MOD;
}

Mat Add(Mat& a, Mat& b) {
    Mat ret(a.n, b.m, 0);
    for (int i = 0;i < ret.n; ++i) 
        for (int j = 0;j < ret.m; ++j) 
                ret.A[i][j] = add(ret.A[i][j], add(a.A[i][j], b.A[i][j]));
    return ret;
}

Mat Mul(Mat& a, Mat& b) {
    Mat ret(a.n, b.m, 0);
    for (int i = 0;i < ret.n; ++i) 
        for (int j = 0;j < ret.m; ++j) 
            for (int k = 0;k < a.m; ++k) 
                ret.A[i][j] = add(ret.A[i][j], mul(a.A[i][k], b.A[k][j]));
    return ret;
}

Mat& Mul(Mat& a, ll v) {
    for (int i = 0;i < a.n; ++i) 
        for (int j = 0;j < a.m; ++j) 
            a.A[i][j] = mul(a.A[i][j], v);
    return a;
}

Mat& Add(Mat& a, ll v) {
    for (int i = 0;i < a.n; ++i) 
        for (int j = 0;j < a.m; ++j) 
            a.A[i][j] = add(a.A[i][j], v);
    return a;
}

Mat Mfpow(Mat a, ll n) {
    Mat ret = Mat(a.n);
    for (; n; n >>= 1, a = Mul(a, a) )
    	if (n & 1) ret = Mul(ret, a);
    return ret;
}

// 使用
cin >> n >> m;
Mat a(n, n);
cin >> a;
Mat r = Mfpow(a, m); 
cout << r << endl;