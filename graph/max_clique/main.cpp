// n = |V| d = adj matrix
int maxClique(int n, auto d) {
    vector<ll> G(n+1);
    for (int i = 1;i <= n; ++i) {
        for (int j = 1;j <= n; ++j) {
            if (d[i][j]) G[i] |= 1ll<<(j-1);
        }
    }
    struct custom_hash {
        static uint64_t splitmix64(uint64_t x) {
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }

        size_t operator()(uint64_t x) const {
            static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
            return splitmix64(x + FIXED_RANDOM);
        }
    };
    unordered_map<ll,int,custom_hash> f;
    function<int(ll)> solve = [&](ll mask) {
        if (f.find(mask) != f.end()) return f[mask];
        for (int i = n-1;i >= 0; --i) if (mask>>i & 1){
            return f[mask] = max(solve(mask ^ (1ll<<i)), 1 + solve(mask & G[i+1]));
        }
        return 0;
    };
    return solve((1ll<<n)-1);
}