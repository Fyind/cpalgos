vector<int> factors(int x) {
    vector<int> ret;
    for (int i = 1;i*i <= x; ++i) if (x % i == 0) {
        ret.push_back(i);
        if (i != x/i) ret.push_back(x/i);
    }
    return ret;
}