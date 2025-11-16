struct Trie {
    #define a0 'a' // lowercase
    #define ind (c-a0)

    vector<vector<int>> ch;
    vector<int> cnt;
    int tot;
    Trie(int n) : ch(n+1,vector<int>(26)), cnt(n+1), tot(0) {}
   
    void insert(string s) {
        int u = 0; 
        for (auto c : s) {
            if (!ch[u][ind]) ch[u][ind] = ++tot;
            u = ch[u][ind];
        }
        cnt[u]++;
    }
    int find(string s) {
        int u = 0;
        for (auto c : s) {
            if (!ch[u][ind]) return -1; // fail
            u = ch[u][ind];
        }
        return cnt[u];
    }
};