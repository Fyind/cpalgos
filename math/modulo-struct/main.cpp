const int MOD = 1e9 + 7;
// assume -MOD <= x < 2MOD
int getabs(int x) {
    if (x < 0) x += MOD;
    if (x >= MOD) x -= MOD;
    return x;
}
template<class T>
T fpow(T a, ll b) {
    T res = 1;
    for (; b; b /= 2, a *= a) {
        if (b % 2) {
            res *= a;
        }
    }
    return res;
}

struct Z {
    int x;
    Z(int x = 0) : x(getabs(x)) {}
    Z(ll x) : x(getabs(x % MOD)) {}
    int val() const {
        return x;
    }
    Z operator-() const {
        return Z(getabs(MOD - x));
    }
    Z inv() const {
        assert(x != 0);
        return fpow(*this, MOD - 2);
    }
    Z &operator*=(const Z &rhs) {
        x = ll(x) * rhs.x % MOD;
        return *this;
    }
    Z &operator+=(const Z &rhs) {
        x = getabs(x + rhs.x);
        return *this;
    }
    Z &operator-=(const Z &rhs) {
        x = getabs(x - rhs.x);
        return *this;
    }
    Z &operator/=(const Z &rhs) {
        return *this *= rhs.inv();
    }
    friend Z operator*(const Z &lhs, const Z &rhs) {
        Z res = lhs;
        res *= rhs;
        return res;
    }
    friend Z operator+(const Z &lhs, const Z &rhs) {
        Z res = lhs;
        res += rhs;
        return res;
    }
    friend Z operator-(const Z &lhs, const Z &rhs) {
        Z res = lhs;
        res -= rhs;
        return res;
    }
    friend Z operator/(const Z &lhs, const Z &rhs) {
        Z res = lhs;
        res /= rhs;
        return res;
    }
    friend std::istream &operator>>(std::istream &is, Z &a) {
        ll v;
        is >> v;
        a = Z(v);
        return is;
    }
    friend std::ostream &operator<<(std::ostream &os, const Z &a) {
        return os << a.val();
    }
};

const int maxinv = 5e5 + 5;
Z inv[maxinv], fac[maxinv], invfac[maxinv];

void init() {
    inv[1] = 1;
    for(int i = 2; i < maxinv; ++ i) {
        inv[i] = Z(MOD-MOD/i) * inv[MOD%i];
    }
    fac[0] = invfac[0] = 1;
    for (int i = 1;i < maxinv; ++i) {
        fac[i] = fac[i-1]*i;
        invfac[i] = invfac[i-1]*inv[i];
    }
}

Z c(int n, int k) {
    return (k < 0 || k > n) ? 0 : fac[n] * invfac[n-k] * invfac[k];
}