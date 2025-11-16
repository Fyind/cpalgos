string tostr(ll x) {
    if (x == 0) return "0";
    string ret = "";
    while (x) {
        ret += '0' + (x % 10);
        x /= 10;
    }
    reverse(ret.begin(), ret.end());
    return ret;
}

ll toint(string x) {
    ll ret = 0;
    for (int i = 0;i < sz(x); ++i) {
        ret = ret*10 + x[i] - '0';
    }
    return ret;
}