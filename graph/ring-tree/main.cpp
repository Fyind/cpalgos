struct RingTree {
    int n;
    vector<vector<int>> G;
    vector<bool> isr;
    vector<int> in, ring;

    RingTree(int n) : n(n), G(n+1), isr(n+1, 1), in(n+1) {}

    void addedge(int a, int b) { // 无向边
        G[a].push_back(b);
        G[b].push_back(a);
        in[a]++; in[b]++;
    }

    void calc() {
        queue<int> q;
        for (int i = 1;i <= n; ++i) if (in[i] == 1) q.push(i);
        while (!q.empty()) {
            int hd = q.front(); q.pop();
            isr[hd] = 0;
            for (auto v : G[hd]) if (in[v] > 1) {
                in[v]--;
                if (in[v] == 1) q.push(v);
            }
        }
        for (int i = 1;i <= n; ++i) if (isr[i]) {
            ring.push_back(i);
        }
    }
};