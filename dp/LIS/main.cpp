int low[maxn];
int LIS(int *A, int n) { // 最长不下降子序列
    int ans = 0;
    fill(low+1, low+n+1, 1e9);
    for (int i = 1;i <= n; ++i) {
        if (ans == 0 || A[i] >= low[ans]) low[++ans] = A[i];
        else low[upper_bound(low+1, low+ans+1, A[i]) - low] = A[i];
    }
    return ans;
}

int LIS(int *A, int n) { // 最长严格上升子序列
    int ans = 0;
    fill(low+1, low+n+1, 1e9);
    for (int i = 1;i <= n; ++i) {
        if (ans == 0 || A[i] > low[ans]) low[++ans] = A[i];
        else low[lower_bound(low+1, low+ans+1, A[i]) - low] = A[i];
    }
    return ans;
}

int LDS(int *A, int n) { // 最长不下降子序列
    int ans = 0;
    fill(low+1, low+n+1, 1e9);
    for (int i = 1;i <= n; ++i) {
        if (ans == 0 || -A[i] >= low[ans]) low[++ans] = -A[i];
        else low[upper_bound(low+1, low+ans+1, -A[i]) - low] = -A[i];
    }
    return ans;
}