struct Prime {
    int n;
    vector<int> prime, nxt, mu;
    vector<bool> isp;
    
    Prime(int n) : n(n), prime(1), nxt(n+1), mu(n+1), isp(n+1,1) { calc(); }

    void calc() {
        isp[1] = 0; mu[1] = 1;
        for (int i = 2;i <= n; ++i) {
            if (isp[i]) prime.push_back(i), nxt[i] = i, mu[i] = -1;
            for (int j = 1;j < sz(prime) && i*prime[j] <= n; ++j) {
                isp[i*prime[j]] = 0;
                nxt[i*prime[j]] = prime[j];
                if (i % prime[j] == 0) {
                    mu[prime[j] * i] = 0;
                    break;
                } else mu[prime[j]*i] = mu[prime[j]] * mu[i];
            }
        }
        for (int i = 1;i <= n; ++i) mu[i] += mu[i-1];
    }
    
    vector<pair<int,int>> factorize(int x) { 
        vector<pair<int,int>> ret;
        while (x != 1) {
            int p = nxt[x];
            if (ret.empty() || ret.back().first != p) ret.push_back({p, 1});
            else ret.back().second++;
            x /= p;
        }
        return ret;
    }
};