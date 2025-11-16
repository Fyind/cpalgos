int M[maxn], low[maxn];
int LIS(int *A, int n) {
    int ans = 0;
    fill(low+1, low+n+1, 1e9);
    for (int i = 1;i <= n; ++i) {
        if (ans == 0 || A[i] >= low[ans]) low[++ans] = A[i];
        else low[upper_bound(low+1, low+ans+1, A[i]) - low] = A[i];
    }
    return ans;
}

int LCS(int *A, int *B, int n) {
    fill(M, M+n+1, 1e9);
    for (int i = 1;i <= n; ++i) M[A[i]] = i;
    for (int i = 1;i <= n; ++i) B[i] = M[B[i]];
    return LIS(B, n);
}