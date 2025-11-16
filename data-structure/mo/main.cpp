struct Mo {
    typedef int T; // 答案的类型
 
    int l = 1, r = 0; 
    T cur; // 当前答案
 
    inline void init() { // 计算初始情况
        cur = 0;
    }
 
    inline void Add(int x) { // 增加一个元素,位置为x
        cnt[A[x]]++;
        if (cnt[A[x]] == 1) cur++;
    }
 
    inline void Sub(int x) { // 减少一个元素
        cnt[A[x]]--;
        if (cnt[A[x]] == 0) cur--;
    }
 
    inline void getanswer(int l, int r, int k, int id) {
        ans[id] = cur;
    }
 
    struct Q {
        int l, r, k, id;
    };
 
    vector<Q> qes;
    int m = 0, siz = 0;
 
    Mo() {}
    
    inline void addquery(int l,int r,int id) {
        qes.push_back({l, r, m++,id});
    }
 
    void calc() {
        siz = sqrt(m); 
        sort(qes.begin(), qes.end(), [&](Q a, Q b) {
            return a.l/siz == b.l/siz ? a.r < b.r : a.l/siz < b.l/siz;
        });
        init();
        for (auto& [ql, qr, ind, id] : qes) {
            while (ql < l) Add(--l);
            while (qr > r) Add(++r);
            while (ql > l) Sub(l++);
            while (qr < r) Sub(r--);
            getanswer(l, r, ind, id);
        }
    }
};