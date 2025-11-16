void exgcd(ll a, ll b, ll& d, ll& x, ll& y) {
    if (!b) { d = a; x = 1; y = 0; }
    else { exgcd(b, a%b, d, y, x); y -= x*(a/b); }
}

ll dx, dy; // x, y 的步长

bool equiv(ll a, ll b, ll c, ll& x, ll& y) {
    // x, y 都是非负解
    ll d;
    exgcd(a, b, d, x, y);
    if (c % d != 0) return false;
    x *= c/d; y *= c/d;

    ll k;
    dx = max(-b/d,b/d);
    dy = max(-a/d,a/d);

    x = ((x % dx) + dx) % dx;
    y = (c-a*x)/b;

    if (y < 0) {
        y = ((y % dy) + dy) % dy;
        x = (c-b*y)/a;
    }
    if ((a ^ b) >= 0) dy = -dy;
    return true;
}