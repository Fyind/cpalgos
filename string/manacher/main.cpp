struct Manacher {
    vector<int> p; 
    string s = "~|";
    Manacher(string &t) : p(sz(t)*2+2) {
        for (auto c : t) s += c, s += '|';
        for (int i = 1,r = 0, mid = 0;i < sz(s); ++i) {
            if (i <= r) p[i] = min(p[mid*2-i],r-i+1);
            while (s[i-p[i]] == s[i+p[i]]) p[i]++;
            if (p[i]+i > r) r = p[i]+i-1, mid = i;
        }
    }
    int d1(int i) {
        return p[i*2+2]/2;
    }
 
    int d2(int i) {
        return p[i*2+3]/2;
    }
    
};