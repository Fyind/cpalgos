const ll MOD = 4179340454199820289;
const ll G = 3, Gi = 1393113484733273430;
// const ll MOD = 998244353;
// const ll G = 3, Gi = 332748118;
ll mul(ll a, ll b) {
    return ((__int128)a * b) % MOD;
}

ll fpow(ll a, ll n) {
    a %= MOD; ll ret = 1;
    for (; n; n >>= 1, a = mul(a, a) )
    	if (n & 1) ret = mul(ret, a);
    return ret;
}

void ntt(vector<ll> &a, int len, int op) {
    while (sz(a) < len) a.push_back(0);
    vector<int> R(len);
    R[0] = 0;
    for (int i = 1;i < len; ++i) {
        R[i] = (R[i>>1]>>1) + (i&1)*(len>>1);
        if (i < R[i]) swap(a[i], a[R[i]]);
    }
    for(int mid = 1; mid < len; mid <<= 1) {	
		ll Wn = fpow( op == 1 ? G : Gi , (MOD - 1) / (mid << 1));
		for(int j = 0; j < len; j += (mid << 1)) {
			ll w = 1;
			for(int k = 0; k < mid; k++, w = mul(w, Wn)) {
                ll x = a[j + k], y = mul(w, a[j + k + mid]);
                a[j + k] = (x + y) % MOD,
                a[j + k + mid] = (x - y + MOD) % MOD;
			}
		}
	}
    ll iv = fpow(len, MOD - 2);
    if (op == -1) for(int i = 0; i < len; i++) a[i] = mul(a[i], iv);
}

vector<ll> convolution(vector<ll>& a, vector<ll>& b) {
    int len = 1;
    int lans = sz(a) + sz(b) - 1;
    while (len < lans) len <<= 1;
    ntt(a, len, 1);
    ntt(b, len, 1);
    vector<ll> ret(lans);
    for (int i = 0;i < len; ++i) a[i] = mul(a[i], b[i]);
    ntt(a, len, -1);
    for (int i = 0;i < lans; ++i) ret[i] = a[i];
    return ret;
}