template <class T>
T randint(T l, T r = 0) {
    static mt19937 eng(time(0));
    if (l > r)
        swap(l, r);
    uniform_int_distribution<T> dis(l, r);
    return dis(eng);
}

ll Pollard_Rho(ll N) {
    if (N == 4)
        return 2;
    if (is_prime(N))
        return N;
    while (1) {
        ll c = randint(1ll, N - 1);
        auto f = [=](ll x) { return ((__int128)x * x + c) % N; };
        ll t = 0, r = 0, p = 1, q;
        do {
            for (int i = 0; i < 128; ++i) {
                t = f(t), r = f(f(r));
                if (t == r || (q = (__int128)p * abs(t - r) % N) == 0)
                    break;
                p = q;
            }
            ll d = gcd(p, N);
            if (d > 1)
                return d;
        } while (t != r);
    }
}


set<ll> prim_factors(ll n) {
    if (is_prime(n)) {
        return {n};
    }
    if (n <= 1) return {}; // n != 0
    
    ll p = Pollard_Rho(n);
    while (n % p == 0) n /= p;

    auto v1 = prim_factors(p);
    auto v2 = prim_factors(n);
    for (auto x : v2) v1.insert(x);

    return v1;
}

vector<pair<ll,int>> factorize(ll n) {
    auto v = prim_factors(n);
    vector<pair<ll,int>> ret;
    for (auto p : v) {
        ret.push_back({p, 0});
        while (n % p == 0) { 
            n /= p;
            ret.back().second++;
        }
    }
    return ret;
}