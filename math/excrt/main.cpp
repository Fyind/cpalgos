void exgcd(ll a, ll b, ll& d, ll& x, ll& y) {
    if (!b) { d = a; x = 1; y = 0; }
    else { exgcd(b, a%b, d, y, x); y -= x*(a/b); }
}

bool equiv(ll a, ll b, ll c, ll& x, ll& y) {
    // x 是最小正整数解
    ll d;
    exgcd(a, b, d, x, y);
    if (c % d != 0) return false;
    x *= c/d;
    ll k = b/d;
    x = (x % k + k) % k;
    y = (c - a*x)/b;
    return true;
}
struct Excrt {
    // x === ai mod ni
    ll a = 0, n = 0; // answer in a
    Excrt() {}
    bool add(ll ta, ll tn) {
        if (n == 0) {
            a = ta; n = tn;
        } else {
            ll g = __gcd(n, tn);
            ll x, y;
            if (!equiv(n, tn, (ta-a%tn+tn)%tn, x, y)) return false; // no solution
            a += n*x;
            n = n/g*tn;
            a = (a % n + n) % n;
        }
        return true;
    }
};