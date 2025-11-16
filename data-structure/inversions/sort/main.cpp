template<class It>
ll cnt_inv(It l, It r) {
	if (r-l <= 1) return 0;
	auto m = l + (r-l)/2;
	ll ans = cnt_inv(l,m) + cnt_inv(m,r);
	auto p = l, q = m; int i = 0;
    vector<typename iterator_traits<It>::value_type> buf(r-l);
	while (p < m || q < r){
		if (q >= r || (p < m && *p <= *q)) buf[i++] = *p++;
		else buf[i++] = *q++, ans += m-p;
	}
	for(int i = 0; i < sz(buf); ++i) *l++ = buf[i]; 
	return ans;
}