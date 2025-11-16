struct ConvexHullTrick {
    // find minimun,  k decreases
    // find maximum,  k increases
    typedef ll T;
    typedef pair<T,T> line;
    vector<long double> x;
    vector<line> q;
    
    long double intersect(line l1, line l2) {
        return (long double)(l2.second-l1.second)/(l1.first-l2.first);;
    }
    void addline(T k, T b) {
        while (!q.empty() && intersect(q.back(), {k,b}) <= x.back()) q.pop_back(), x.pop_back();
        x.push_back(q.empty()?-(1e18):intersect(q.back(), {k,b})), q.push_back({k,b});
    }
    T query(int pos) {
        int k = upper_bound(x.begin(), x.end(), pos) - x.begin()-1;
        return q[k].first * pos + q[k].second;
    }
};