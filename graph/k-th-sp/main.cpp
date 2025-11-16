vector<pair<int,ll>> G[maxn];
vector<ll> kShortestPath(int n, int s,int t, int k) {
    vector<ll> d(n+1, 1e18), ans; d[s] = 0;
    vector<int> done(n+1), cnt(n+1);
    priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> q;
    q.push({d[s],s});
    while (!q.empty()) {
        int x = q.top().second; q.pop();
        if (done[x]) continue; else done[x] = 1;
        for (auto [v,len] : G[x]) if (d[v] > d[x] + len) 
            d[v] = d[x] + len, q.push({d[v],v});
    }
    q.push({d[s],s});
    while (!q.empty()) {
        auto [pl,x] = q.top(); q.pop();
        if (++cnt[x] > k) continue;
        if (x == t) ans.push_back(pl);
        for (auto [v,len] : G[x]) q.push({pl+len, v});
    }
    sort(ans.begin(),ans.end());
    return ans;
}