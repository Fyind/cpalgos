struct SAM {
    struct Node {
        vector<int> ch;
        int len=0,fa=0; // len=longest,minlen = len[fa]+1
        int leaf=-1; // leaf & endpos
        Node() : ch(26) {}
    };
    vector<Node> t;
    int las = 1,tot = 1,slen=0;
    SAM() : t(2) {} // root=1
    int newnode(int l=-1) { if (tot+1 == sz(t)) t.resize(sz(t)<<1);  t[tot+1].leaf = l; return ++tot;}
    void newstring() { las = 1; } // general
    void addchar(char c) {
        c -= 'a';
        int p = las; 
        if (t[p].ch[c]) { // general
            int x = t[p].ch[c];
            if (t[p].len + 1 == t[x].len) {
                las = x;
                return;
            } else {
                int y = newnode(); t[y].ch = t[x].ch; t[y].fa = t[x].fa;
                t[y].len = t[p].len+1;
                while (p && t[p].ch[c]==x) t[p].ch[c]=y,p=t[p].fa;
                t[x].fa = y;
                las = y;
                return;
            }
        } // general
        las = newnode(slen++); int np = las;
        t[np].len = t[p].len + 1;
        while (p && !t[p].ch[c]) t[p].ch[c] = np, p = t[p].fa;
        if (!p) t[np].fa = 1;
        else {
            int q = t[p].ch[c];
            if (t[p].len + 1 == t[q].len) t[np].fa = q;
            else {
                int nq = newnode(); t[nq].ch = t[q].ch; t[nq].fa = t[q].fa;
                t[nq].len = t[p].len + 1;
                t[q].fa = t[np].fa = nq;
                while (p && t[p].ch[c] == q) t[p].ch[c] = nq, p = t[p].fa;
            }
        }
    }
    vector<vector<int>> G;
    vector<int> cnt;
    inline void solve(){
        G.assign(tot+1,vector<int>());
        cnt.assign(tot+1,0);
        for (int i = 2;i <= tot; ++i) {
            G[t[i].fa].push_back(i);
        }
    }
    ll ans = 0;
    void dfs(int x,int fa) {
        if (t[x].leaf != -1) {
            cnt[x] = 1;
        }
        for (auto v : G[x]) {
            dfs(v, x);
            cnt[x] += cnt[v];
        }
        if (fa && cnt[x] > 1)
            ans = max(ans, 1ll * cnt[x] * t[x].len);
    }

};