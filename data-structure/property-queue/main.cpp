struct PropertyQueue {

    typedef ll T;

    static T zero() {
        return 0;
    }

    static T calc(T x, T y) {
        return x + y;
    }

    struct PropertyStack {
        vector<T> maxs;   
        vector<T> s;

        T get() {
            if (maxs.empty()) return zero();
            return maxs.back();
        }

        void push(T x) {
            s.push_back(x);
            maxs.push_back(calc(get(), x));
        }     

        T pop() {
            T ret = s.back();
            s.pop_back();
            maxs.pop_back();
            return ret;
        }

        bool empty() {
            return s.empty();
        }
    };

    PropertyStack s1, s2;
    
    void push(T x) {
        s2.push(x);
    }

    void pop() {
        if (s1.empty()) {
            while (!s2.empty()) s1.push(s2.pop());
        }
        s1.pop();
    }

    T get() {
        return calc(s1.get(), s2.get());
    }

    bool empty() {
        return s1.empty() && s2.empty();
    }
};