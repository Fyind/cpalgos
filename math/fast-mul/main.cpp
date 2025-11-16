#include<cstdio>
#include<iostream>
using namespace std;
typedef long long ll;
const int MOD = 998244353;

inline ll add(ll a, ll b) { // 带减法
    return ((a + b) % MOD + MOD) % MOD;
}
ll mul(ll a, ll b) {
    return (a * b) % MOD;
}

ll fmul(ll a, ll b, ll& Mod)  {
	ll rt (0) ;
	for (; b; b >>= 1, ( a <<= 1 ) %= Mod)
		if (b & 1) {
			(rt += a) %= Mod ;
		}
	return rt;
}

ll fpow(ll a, ll n) {
    a %= MOD; ll ret = 1;
    for (; n; n >>= 1, a = mul(a, a))
    	if (n & 1) ret = mul(ret, a);
    return ret;
}


int main() {
	cout << fpow(2,10) << endl;
	return 0;
}

// special mod
ll mul(ll a, ll b, ll mod = MOD) {
    return (a * b) % mod;
}

ll fpow(ll a, ll n, ll mod) {
    if (a % mod == 0) return 0;
    a %= mod; ll ret = 1;
    for (; n; n >>= 1, a = mul(a, a, mod))
    	if (n & 1) ret = mul(ret, a, mod);
    return ret;
}

