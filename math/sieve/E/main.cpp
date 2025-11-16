for (int i = 2;i < maxn; ++i) if (!cnt[i]) 
    for (int j = i;j < maxn; j += i) cnt[j]++;