struct MinMaxStack {
    vector<ll> s, maxs, mins;
    MinMaxStack() {}

    ll min() {
        if (mins.empty()) return 1e18;
        return mins.back();
    }

    ll max() {
        if (maxs.empty()) return -(1e18);
        return maxs.back();
    }

    void push(ll x) {
        s.push_back(x);
        maxs.push_back(std::max(max(), x));
        mins.push_back(std::min(min(), x));
    }

    ll pop() {
        ll ret = s.back();
        s.pop_back();
        maxs.pop_back();
        mins.pop_back();
        return ret;
    }

    bool empty() {
        return s.empty();
    }
};

struct MinMaxQueue {
    MinMaxStack s1, s2;

    MinMaxQueue() {}
    
    void push(ll x) {
        s2.push(x);
    }
    
    ll max() {
        return std::max(s1.max(), s2.max());
    }

    ll min() {
        return std::min(s1.min(), s2.min());
    }

    void pop() {
        if (s1.empty()) {
            while (!s2.empty()) s1.push(s2.pop());
        }
        s1.pop();
    }

    bool empty() {
        return s1.empty() && s2.empty();
    }
};