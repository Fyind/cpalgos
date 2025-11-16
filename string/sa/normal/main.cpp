struct SA {
    int n, m;
    vector<int> sa, rk, height;
    vector<vector<int>> st;
    SA(string& s) : n(sz(s)), m(max(256, n)), sa(n) {
        vector<int> buc(m), x(n); // counting sort
        for (auto c : s) buc[c]++;
        for (int i = 1;i < m; ++i) buc[i] += buc[i-1];
        for (int i = n-1;i >= 0; --i) sa[--buc[x[i] = s[i]]] = i;
        vector<int> y;
        for (int k = 1; k <= n; k <<= 1) {
            y.clear();
            for (int i = n-k; i < n; ++i) y.push_back(i);
            for (int i = 0;i < n; ++i) if (sa[i] >= k) y.push_back(sa[i]-k);
            
            buc = vector<int>(m);
            for (int i = 0;i < n; ++i) buc[x[y[i]]]++;
            for (int i = 1;i < m; ++i) buc[i] += buc[i-1];
            for (int i = n-1;i >= 0; --i) sa[--buc[x[y[i]]]] = y[i];
    
            for (int i = 0;i < n; ++i) y[i] = x[i];
            int p = 1; x[sa[0]] = 0;
            for (int i = 1;i < n; ++i) 
                x[sa[i]] = (y[sa[i-1]]==y[sa[i]] && y[sa[i-1]+k]==y[sa[i]+k]) ? p-1 : p++;
            if (p >= n) break;
        }
    }
    void getheight(string &s) {
        rk.assign(n,0); height.assign(n,0);
        for (int i = 0;i < n; ++i) rk[sa[i]] = i;
        for (int i = 0, k = 0; i < n; ++i) {
            if (rk[i] == 0) continue;
            if (k) --k;
            while (s[i + k] == s[sa[rk[i] - 1] + k] && s[i+k] != '#') ++k;
            height[rk[i]] = k;
        }
        st.assign(n,vector<int>(1+(int)log2(n)));
        for (int i = 0;i < n; ++i) st[i][0] = height[i];
        for (int j = 1;j < sz(st[0]); ++j) 
            for (int i = 0;i+(1<<j)-1 < n; ++i) 
                st[i][j] = min(st[i][j-1], st[i+(1<<(j-1))][j-1]);
    }
    int getlcp(int l, int r) {
        if(l == r) return n - sa[l];
        l++; int k = log2(r - l + 1);
        return min(st[l][k],st[r-(1<<k)+1][k]);
    }
};