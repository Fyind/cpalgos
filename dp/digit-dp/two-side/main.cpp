ll tl = l;
int tota = 0;
while (tl) {
    A[++tota] = tl % 10;
    tl /= 10;
}
ll tr = r;
int totb = 0;
while (tr) {
    B[++totb] = tr % 10;
    tr /= 10;
}
int tot = max(tota, totb);

pair<ll,ll> dfs(int pos, int l1, int l2) {
    if (pos == 0 || (l1 == 0 && l2 == 0)) {
        // 边界
    }

    auto &cur = dp[pos][l1][l2];
    if (cur.first != -1) return dp[pos][l1][l2];
    cur = {-1,0};

    int down = l1 ? A[pos] : 0;
    int up = l2 ? B[pos] : 9;
    for (int i = down;i <= up; ++i) {
        // ...
    }

    return cur;
}