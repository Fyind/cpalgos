inv[1] = 1;
for(int i = 2; i <= n; ++ i) {
    inv[i]=(ll)(MOD-MOD/i)*inv[MOD%i]%MOD;
}