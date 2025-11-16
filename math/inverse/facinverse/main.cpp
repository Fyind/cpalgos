// 逆元数组大小开够
inv[1] = 1;
for(int i = 2; i <= n; ++ i) {
    inv[i]=(ll)(MOD-MOD/i)*inv[MOD%i]%MOD;
}
f[0] = rf[0] = 1;
for (int i = 1;i <= n; ++i) {
    f[i] = mul(f[i-1], i);
    rf[i] = mul(rf[i-1], inv[i]);
}