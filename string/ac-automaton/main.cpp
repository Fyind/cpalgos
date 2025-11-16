// Advanced: Build Suffix Tree
// maxn = sum of |s|
int ch[maxn][26]; // next state
int lnk[maxn]; // suffix link
int fin[maxn]; // if fin state
int tot; // init=0
int cnt[maxn];
vector<int> ids[maxn];
vector<int> sG[maxn]; // suffix tree graph
int ans[maxn];

void acbuild(vector<string> &vs) {
    for (int i = 0;i < sz(vs); ++i) {
        int cur = 0;
        for (auto c : vs[i]) { // a is alphabet
            if (!ch[cur][c-'a']) ch[cur][c-'a'] = ++tot;
            cur = ch[cur][c-'a'];
        }
        ids[cur].push_back(i+1);
    }
    queue<int> q;
    for (int i = 0;i < 26; ++i) 
        if (ch[0][i]) q.push(ch[0][i]);
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = 0;i < 26; ++i) {
            int v = ch[u][i];
            if (v) lnk[v] = ch[lnk[u]][i], q.push(v);
            else ch[u][i] = ch[lnk[u]][i];
        }
    }
    for (int i = 1;i <= tot; ++i) {
        sG[lnk[i]].push_back(i);
    }
}

void dfs(int x,int fa) {
    for (auto v : sG[x]) {
        dfs(v, x);
        cnt[x] += cnt[v];
    }
    for (auto id : ids[x]) {
        ans[id] = cnt[x];
    }
}

void query(string &s) {
    int i = 0;
    for (auto c : s) {
        i = ch[i][c-'a'];
        cnt[i]++;
    }
    dfs(0, -1);
}