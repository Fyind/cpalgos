for (ll l = 1, r = 0; l <= n; l = r+1) {
    r = n/(n/l);
    ans = add(ans, mul(add(sum(r),MOD-sum(l-1)), n/l%MOD));
}