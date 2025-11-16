template<class data_t=int,class meta_t=int, class lazy_t=meta_t> 
struct Splay {
    struct node {
        int p=0, c[2]={}, siz=0;
        data_t v; meta_t mv, sum; lazy_t lz;
        bool islazy=0;
        node() {}
        node(int fa,data_t v,meta_t mv) : p(fa), siz(1), v(v), mv(mv),sum(mv) {}
        operator meta_t() const { return mv; }

        static meta_t combine(meta_t a,meta_t b) { // change pushup
            return meta_t{}; // pass
        }
        void apply(lazy_t op, node* ls, node* rs) {
            // update mv, sum, lz
            auto [ai, bi] = op;
            v.f += ai * ls->siz + bi;
            v.rf += ai * (siz-1) + bi; 
            if (islazy) {
                lz.first += ai;
                lz.second += bi;
            } else {
                lz = op;
            }
        }
    };
    #define lson t[t[x].c[0]]
    #define rson t[t[x].c[1]]
    vector<node> t;
    int root = 0;
    Splay() : t(1) {}
    
    inline int newnode(int fa,int k,data_t v, meta_t mv) {
        t.push_back(node(fa, v, mv));
        if (fa) t[fa].c[k] = sz(t)-1;
        return sz(t)-1;
    }
    inline void pushdown(int x) { // tochange
        if (!t[x].islazy) return;
        if (t[x].c[0]) t[t[x].c[0]].apply(t[x].lz, &t[t[t[x].c[0]].c[0]], &t[t[t[x].c[0]].c[1]]), t[t[x].c[0]].islazy = 1;
        if (t[x].c[1]) t[t[x].c[1]].apply({t[x].lz.first, t[x].lz.second + t[x].lz.first * (t[t[x].c[0]].siz+1)}, &t[t[t[x].c[1]].c[0]], &t[t[t[x].c[1]].c[1]]), t[t[x].c[1]].islazy = 1;
        t[x].islazy = false;
    }
    inline void pushup(int x) {
        t[x].siz = t[t[x].c[0]].siz + t[t[x].c[1]].siz + 1; 
        if (t[x].c[0]) t[x].sum = node::combine(t[t[x].c[0]].sum, t[x].mv);
        else t[x].sum = t[x].mv;
        t[x].v.rf = t[x].v.f;
        if (t[x].c[1]) t[x].sum = node::combine(t[x].sum, t[t[x].c[1]].sum), t[x].v.rf = t[t[x].c[1]].v.rf;
    }
    inline void connect(int p, int x, int k=0) {
        t[x].p = p;
        if (p) t[p].c[k] = x;
    }
    inline void rotate(int n) { // assume this is not root
        int p = t[n].p,pp = t[p].p,k = t[p].c[1] == n;
        connect(p, t[n].c[k^1], k),connect(pp, n, t[pp].c[1]==p),connect(n,p,k^1);
        pushup(p), pushup(n);
    }
    int splay(int n, int s=0) {
        if (!n) return 0; 
        for (int m=t[n].p,l=t[m].p; t[n].p != s; rotate(n),m=t[n].p,l=t[m].p) 
            if (l != s) (t[l].c[0] == m) == (t[m].c[0] == n) ? rotate(m) : rotate(n);
        return s ? n : root=n;
    }

    inline bool empty() { return size() == 0; }
    inline int size() { return t[root].siz; }
    inline node* end() { return &t[0]; }
    inline node* begin() { return kth(1); }
    node& operator[](int i) { return *kth(i); }

    void push_back(data_t v, meta_t mv) {
        if (!root) {
            root = newnode(0, 1, v, mv);
            return;
        }
        int x = root, p = 0;
        while (x) {
            pushdown(x);
            p = x;
            x = t[x].c[1];
        }
        t[p].c[1] = newnode(p, 1, v, mv);
        splay(t[p].c[1]);
    }

    void push_front(data_t v, meta_t mv) {
        if (!root) {
            root = newnode(0, 1, v, mv);
            return;
        }
        int x = root, p = 0;
        while (x) {
            pushdown(x);
            p = x;
            x = t[x].c[0];
        }
        t[p].c[0] = newnode(p, 0, v, mv);
        splay(t[p].c[0]);
    }

    node* kth(int k) {
        if (k <= 0 || k > size()) return end();
        int x = root;
        while (true) {
            pushdown(x);
            int rank = lson.siz + 1;
            if (rank == k) return &t[splay(x)];

            if (rank > k) x = t[x].c[0];
            else x = t[x].c[1], k -= rank;  
        }
        assert(false);
        return end();
    }

    node* query(int l,int r) {
        // assert(!(l <= 0 || r > size() || l > r)); 
        int pre = kth(l-1) - &t[0];
        int nxt = kth(r+1) - &t[0];
        if (!pre && !nxt) return &t[root];
        if (!pre) return &t[t[nxt].c[0]];
        if (!nxt) return &t[t[pre].c[1]];
        splay(pre, nxt);
        return &t[t[pre].c[1]];
    }

    void update(int l,int r,lazy_t lz) {
        int x = query(l, r) - &t[0];
        t[x].apply(lz, &lson, &rson); t[x].islazy = true;
        pushdown(x); splay(x);
    }

    void insert(int i, data_t v, meta_t mv) {
        // insert after index i
        if (i == 0) push_front(v, mv);
        else if (i == size()) push_back(v, mv);
        else {
            int p1 = kth(i+1) - &t[0];
            int p0 = kth(i) - &t[0];
            splay(p1, p0);
            t[p1].c[0] = newnode(p1, 0, v, mv);
            splay(t[p1].c[0]);
        }
    }

    void erase(int l, int r) {
        auto x = query(l, r) - &t[0];
        int fa = t[x].p;
        if (!fa) {
            root = 0;
            return;
        }
        int k = t[fa].c[1] == x;
        t[fa].c[k] = 0;
        pushup(fa); splay(fa);
    }


};