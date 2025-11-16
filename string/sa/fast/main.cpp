struct SuffixArray {
    int n,p=0;
    vector<int>bu,rk,sa,id;
    inline void upd(int x,int y,int i){rk[y] = id[x] == id[y] && id[x+i] == id[y+i]?p:++p;}
    SuffixArray(string &s) : n(sz(s)), bu(256),rk(n+2),sa(n+2),id(n+2) {
        for(int i = 1;i <= n;++i) ++bu[s[i-1]];
        for(int i = 1;i < 256;++i) bu[i] += bu[i-1];
        for(int i = n;i;--i) sa[bu[s[i-1]]--] = i;
        for(int i = 1;i <= n;++i) rk[sa[i]] = s[sa[i-1]-1] == s[sa[i]-1]?p:++p;
        for(int i = 1;i < n && p < n;i <<= 1){
            bu.assign(p+1,0);
            for(int j = n-i+1;j <= n;++j) id[j-n+i] = j;
            for(int j = 1,k = i;j <= n;++j){++bu[rk[j]];if(sa[j] > i) id[++k] = sa[j]-i;}
            for(int j = 1;j <= p;++j) bu[j] += bu[j-1];
            for(int j = n;j;--j) sa[bu[rk[id[j]]]--] = id[j],id[j] = rk[j];
            p = 0;
            for(int j = 1;j <= n;++j) upd(sa[j-1],sa[j],i);
        }
        for(int i = 0;i < n;++i) sa[i] = sa[i+1]-1; //indexed with 0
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