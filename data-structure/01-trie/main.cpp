struct Trie01 {
    int ch[maxn*33][2];
    int val[maxn*33], sum[maxn*33];
    int tot;

    Trie01() {
        tot = 0;
        memset(ch, 0, sizeof(ch));
        memset(val, 0, sizeof(val));
        memset(sum, 0, sizeof(sum));
    }

    int hasi(int mask, int i) {
        return (mask & (1<<(i-1))) != 0;
    }
    int seti(int mask, int i) {
        return mask | (1<<(i-1));
    }
    void insert(int x, int cnt) {
        int u = 0;
        for (int i = 32; i >= 1; --i) {
            int nxt = hasi(x, i);
            if (!ch[u][nxt]) ch[u][nxt] = ++tot;
            u = ch[u][nxt];
            sum[u] += cnt;
        }
        val[u] += cnt;
    }

    int find(int x) {
        int u = 0;
        for (int i = 32; i >= 1; --i) {
            int nxt = hasi(x, i);
            u = ch[u][nxt];
        }
        return val[u];
    }

    void del(int x, int cnt) {
        int u = 0;
        for (int i = 32; i >= 1; --i) {
            int nxt = hasi(x, i);
            u = ch[u][nxt];
            sum[u] -= cnt;
        }
        val[u] = 0; // val[u] -= cnt
        return;
    }

    int maxxor(int x) {
        int u = 0;
        int ans = 0;
        for (int i = 32; i >= 1; --i) {
            int nxt = hasi(x, i);
            if (sum[ch[u][!nxt]] > 0) { u = ch[u][!nxt]; ans = seti(ans, i); }
            else u = ch[u][nxt];
        }
        return ans;
    }
};