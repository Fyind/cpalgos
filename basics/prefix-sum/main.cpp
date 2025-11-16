vector<pair<int,ll>> A, B;
map<int,ll> sum;
// insert values in A
sort(A.begin(), A.end());
for (auto [a, b] : A) {
    if (B.empty() || B.back().first != a) B.push_back({a, b});
    else B.back().second += b;
}
int last = INT_MIN;
ll a = 0, d = 0;
for (auto [xi, ai] : B) {
    a += d*(xi - last) + ai; // 2d
    d += ai; // 1d
    last = xi;
    sum[xi] = a;
}