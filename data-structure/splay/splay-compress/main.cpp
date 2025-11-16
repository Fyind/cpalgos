template<class data_t=int, class Comp=std::less<data_t>> 
struct Splay {
    struct node {
        int p=0, c[2]={}, siz=0;
        data_t v;
        node() {}
        node(int fa,data_t v) : p(fa), siz(1), v(v) {}
        operator data_t() const { return v; }
    };
    vector<node> t;
    int root = 0;
    Splay() : t(1) {}

    inline int newnode(int fa,int k,data_t v) {
        t.push_back(node(fa, v));
        if (fa) t[fa].c[k] = sz(t)-1;
        return sz(t)-1;
    }
    inline void pushup(int x) {
        t[x].siz = t[t[x].c[0]].siz + t[t[x].c[1]].siz + 1;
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
    inline node* gethelper(int x,int k) {
        x = x ? t[x].c[k^1] : root;
        while (t[x].c[k]) x = t[x].c[k];
        return &t[splay(x)];
    }
    inline node* getprev(node* x) { return gethelper(splay(x - &t[0]),1); }
    inline node* getnext(node* x) { return gethelper(splay(x - &t[0]),0); }

    inline bool empty() { return size() == 0; }
    inline int size() { return t[root].siz; }
    inline node* end() { return &t[0]; }
    inline node* begin() { return kth(1); }
    inline node* find(data_t v) { auto it =  lower_bound(v); return it->v==v ? it : end(); }

    int splay(int n, int s=0) {
        if (!n) return 0; 
        for (int m=t[n].p,l=t[m].p; t[n].p != s; rotate(n),m=t[n].p,l=t[m].p) 
            if (l != s) (t[l].c[0] == m) == (t[m].c[0] == n) ? rotate(m) : rotate(n);
        return s ? n : root=n;
    }
    
    void insert(data_t v) {
        int x=root, fa=0;
        while (x) fa=x, x=t[x].c[Comp{}(t[x].v,v)];
        splay(newnode(fa,Comp{}(t[fa].v,v),v));
    }

    inline void erase(node* x) { erase(x - &t[0]); }
    void erase(int x) { 
        splay(x);
        int l = t[x].c[0],ls=l, rs = t[x].c[1]; while (t[l].c[1]) l = t[l].c[1]; 
        if (!l || !rs) root = t[x].c[l==0], t[root].p = 0,splay(l);
        else connect(l,rs,1), connect(0,ls,0),splay(rs);
    }

    node* lower_bound(data_t v) {
        int x=root, ret=0, fa=0;
        while (x) ret = !Comp{}(t[x].v, v) && (!ret || !Comp{}(t[ret].v, t[x].v)) ? 
            x : ret, fa=x, x = t[x].c[Comp{}(t[x].v, v)];
        splay(fa); return &t[ret]; 
    }

    inline node* upper_bound(data_t v) {
        int x=root, ret=0, fa=0;
        while (x) ret =  Comp{}(v,t[x].v)  && (!ret || !Comp{}(t[ret].v, t[x].v)) ? 
            x : ret,fa=x, x = t[x].c[!Comp{}(v,t[x].v)];
        splay(fa); return &t[ret]; 
    }
    inline node* kth(int k) {
        if (k <= 0 || k > size()) return end();
        for (int x=root,l;;x = t[x].c[l<k], k -= (l<k?l:0)) 
            if ((l=t[x].c[0] ? t[t[x].c[0]].siz + 1 : 1)==k) return &t[splay(x)];
    }
    inline int getrank(int v) {
        if (!root || getprev(lower_bound(v)) == end()) return 1;
        return t[root].c[0] ? t[t[root].c[0]].siz + 2 : 2;
    }
};