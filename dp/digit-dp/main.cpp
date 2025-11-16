int A[20];
int dp[11][91][91]; // sum <= 90 优化

int dfs(int pos, int sum, int r, int limit) {
    if (pos == 0) {
        if (sum % k == 0 && r == 0) return 1;
        else return 0; 
    }
    
    auto cur = dp[pos][sum][r];
    if (!limit && cur != -1) return cur; 
    cur = 0;

    int mxnum = limit ? A[pos] : 9;
    for (int i = 0;i <= mxnum; ++i) {
        cur += dfs(pos-1, sum + i, (r*10 + i) % k, limit && (i == A[pos]));
    }
    
    if (!limit) dp[pos][sum][r] = cur;
    return cur;
}

int solve(int num) { // A 数组倒着存，数字大用string
    int tot = 0;
    while (num) {
        A[++tot] = (num % 10);
        num /= 10;
    }
    memset(dp, -1, sizeof(dp)); // 初始化成0会炸
    return dfs(tot, 0, 0, 1);
}
