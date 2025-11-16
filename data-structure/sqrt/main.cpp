int bl;
int bi[maxn], bv[maxn], tag[maxn], ans[maxn];

void update(int l, int r) {
    for(int i = l;i <= min(bi[l]*bl, r); ++i) { // 边角料
        if (tag[bi[i]]^bv[i]) ans[bi[i]]--;
        else ans[bi[i]]++;
        bv[i] ^= 1;
    }
    if(bi[l] != bi[r])
        for(int i = (bi[r]-1)*bl + 1;i <= r; ++i) {
           if (tag[bi[i]]^bv[i]) ans[bi[i]]--;
            else ans[bi[i]]++;
            bv[i] ^= 1;
        }

    for(int i = bi[l]+1;i <= bi[r]-1; ++i) { // 分块修改
        tag[i] ^= 1;
        ans[i] = bl - ans[i];
    }
}

int query(int l, int r) {
    int ret = 0;
    for (int i = l; i <= min(bi[l]*bl, r); ++i) ret += tag[bi[i]] ^ bv[i];
    if(bi[l] != bi[r])
        for(int i = (bi[r]-1)*bl + 1;i <= r; ++i) ret +=  tag[bi[i]] ^ bv[i];
    for(int i = bi[l]+1;i <= bi[r]-1; ++i)
        ret += ans[i];
    return ret;
}

bl = sqrt(n);
for (int i = 1;i <= n; ++i) {
    bi[i] = (i-1) / bl + 1;
}