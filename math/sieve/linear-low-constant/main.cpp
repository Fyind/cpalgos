struct Prime {
    const int n = 2e7 + 5;
    vector<int> primes;
    vector<bool> np; // not prime
    
    Prime() : np(n+1) { calc(); }

    void calc() {
        np[1] = 1; 
        for (int i = 2;i <= n; ++i) {
            if (!np[i]) primes.push_back(i);
            for (auto p : primes) {
                if (p * i > n) break;
                np[p * i] = 1;
                if (i % p == 0) break;
            }
        }
    }
};
