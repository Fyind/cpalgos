struct KMP {
    vector<int> f;
    string t; 

    KMP(string &t) : t(t), f(sz(t)+1) {
        for (int i = 1;i < sz(t); ++i) {
            int j = f[i];
            while (j && t[i] != t[j]) j = f[j];
            f[i+1] = t[i] == t[j] ? j+1 : 0;
        }
    }
    
    vector<int> match(string s) {
        vector<int> ans;
        for (int i = 0, j = 0;i < sz(s); ++i) {
            while (j && s[i] != t[j]) j = f[j];
            if (s[i] == t[j]) j++;
            if (j == sz(t)) ans.push_back(i+1-sz(t));
        }
        return ans;
    }
};