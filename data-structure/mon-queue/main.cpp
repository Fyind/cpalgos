n = read(); m = read();
deque<pair<int, int>> q;
write(0); nl;
for (int i = 1;i <= n; ++i) {
    int x; x = read();
    if (!q.empty() && q.front().second < i-m) q.pop_front();
    if (!q.empty()) write(q.front().first),nl;
    while (!q.empty() && x < q.back().first) q.pop_back();
    q.push_back({x, i});
}   