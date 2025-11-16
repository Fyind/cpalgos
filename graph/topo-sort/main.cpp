struct Topo { // index from 1
    int t, ok=1; // ok is whether there is a cycle
    vector<int> topo, c; // sorted in topo(1..n)
    vector<int> s, cycle; // give cycle if false
    Topo(int n) : t(n+1),topo(n+1),c(n+1)  {
        for (int i = 1;i <= n; ++i,s.clear()) 
            if (ok && !c[i] && !dfs(i)) ok = 0;
    }
    bool dfs(int x) {
        c[x] = -1; s.push_back(x);
        for (auto v : G[x]) {
            if (c[v] < 0) {
                s.erase(s.begin(), find(s.begin(), s.end(),v)), cycle = s; 
                return false;
            }
            else if (!c[v] && !dfs(v)) return false;
        }
        c[x] = 1; topo[--t] = x; s.pop_back();
        return true;
    }
};