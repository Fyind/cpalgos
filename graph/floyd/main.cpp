// init: d[i][j] = len(i, j); d[i][i] = 0; else = INF
for (int k = 1;k <= n; ++k) 
    for (int i = 1;i <= n; ++i) 
        for (int j = 1;j <= n; ++j) 
            d[i][j] = min(d[i][j], d[i][k] + d[k][j]);