struct Tarjan {
    // G 编号从1开始 , no multiple edges
    int n, m, timer, cnt;
    vector<vector<int>> oG, bcc, G; // original graph, G: out graph, bcc[i] 第i个强连通分量所有的点
    vector<int> dfn, low, low2,belong, cutv, iscut; // belong: 原图的点缩点后的编号, cutv: cut vertex
    vector<pii> cute; 
    vector<bool> ins;
    stack<int> s;
    
    Tarjan(int n=0) : n(n), m(0), timer(0), cnt(0), oG(n+1), 
        bcc(1),G(1),dfn(n+1,-1),low(n+1),low2(n+1),belong(n+1),iscut(n+1),ins(n+1) {}
    
    void addedge(int a, int b) {
        oG[a].push_back(b);
    }

    void dfs(int x, int fa) {
        dfn[x] = low[x] = low2[x] = ++timer;
        s.push(x); ins[x] = 1;
        int tot = 0;
        for (auto v : oG[x]) {
            if (!~dfn[v]) {
                dfs(v, x);
                if (x == fa) tot++;
                low[x] = min(low[x], low[v]);
                low2[x] = min(low2[x], low2[v]);
                if (low[v] >= dfn[x] && x != fa) {
                    iscut[x] = 1;
                }
                if (low2[v] > dfn[x]) cute.push_back({x, v});
            } else if (ins[v]) low[x] = min(low[x], dfn[v]);
            if (v != fa) low2[x] = min(low2[x], dfn[v]);
        }
        if (tot > 1) iscut[x] = 1;
        if (low[x] == dfn[x]) {
            int now; bcc.push_back(vector<int>()); G.push_back(vector<int>());
            int cur = ++cnt;
            do {
                now = s.top(); s.pop(); ins[now] = 0;
                belong[now] = cur;
                bcc.back().push_back(now);
            } while (now != x);
        }
    }

    void calc() {
        for (int i = 1;i <= n; ++i) if (!~dfn[i]) dfs(i, i);  
        for (int i = 1;i <= n; ++i) {
            if (iscut[i]) cutv.push_back(i);
            int u = belong[i];
            for (auto j : oG[i]) { 
                int v = belong[j];
                if (v != u) G[u].push_back(v);
            }
        } 
    }
};