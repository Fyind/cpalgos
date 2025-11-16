void exgcd(ll a, ll b, ll& d, ll& x, ll& y) {
    if (!b) { d = a; x = 1; y = 0; }
    else { exgcd(b, a%b, d, y, x); y -= x*(a/b); }
}

ll up(ll a, ll b) {
    if (a % b == 0) return a/b;
    if ((a^b) < 0) return a/b;
    else return a/b+1;
}

ll down(ll a, ll b) {
    if (a % b == 0) return a/b;
    if ((a^b) < 0) return a/b-1;
    else return a/b;
}

bool equiv(ll a, ll b, ll c, ll& x, ll& y) {
    // x 是最小正整数解
    ll d;
    exgcd(a, b, d, x, y);
    if (c % d != 0) return false;
    x *= c/d; y *= c/d;
    ll k;
    ll m = b/d;
    if (m < 0) k = up(-x,m)-1;
    else k = down(-x,m)+1;
    x += k*(b/d);
    y -= k*(a/d);
    return true;
}
