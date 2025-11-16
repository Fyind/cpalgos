typedef int T;

struct SplayTree {
    struct node {
        T v; // key;
        node* f=nullptr;
        node* c[2] = {nullptr, nullptr};
        int siz=0;
        node() {}
        node(node* f,int k, int x) : v(x),f(f),siz(1) {
            if (f) f->c[k] = this;
        }
        void pushup() {
            if (!c[0] && !c[1]) {
                siz = 1;
            }
            else if (!c[0]) {
                siz = c[1]->siz + 1;
            }
            else if (!c[1]) {
                siz = c[0]->siz + 1;
            }
            else {
                siz = c[0]->siz + c[1]->siz + 1;
            }
        }
    } *root = nullptr;
    SplayTree() {}

    void rotate(node* n) { // assume this is not root
        int v = n->f->c[0] == n;
        auto p = n->f, m = n->c[v];
        if (p->f) p->f->c[p->f->c[1] == p] = n;
        n->f = p->f, n->c[v] = p;
        p->f = n, p->c[v^1] = m;
        if (m) m->f = p;
        p->pushup(), n->pushup();
    }

    void splay(node*n, node *s=nullptr) {
        while (n->f != s) {
            auto m = n->f, l = m->f;
            if (l == s) rotate(n);
            else if ((l->c[0] == m) == (m->c[0] == n)) rotate(m), rotate(n);
            else rotate(n), rotate(n);
        }
        if (!s) root = n;
    }

    void insert(T v) {
        if (!root) { root = new node(nullptr,0,v); return;}
        for (node* x = root;;) 
            if (v <= x->v && x->c[0]) x = x->c[0];
            else if (v > x->v && x->c[1]) x = x->c[1];
            else { int k = v > x->v; x->c[k] = new node(x,k,v),splay(x->c[k]);return;}  
    }
    node* getelement(node* x,int k) { for (node* v = x; ; v = v->c[k]) if (!v->c[k]) return v; }
    node* gethelper(node* x,int k) {
        if (x == nullptr) x = getelement(root,k);
        else {
            splay(x);
            if (!x->c[k^1]) return nullptr;
            x = getelement(x->c[k^1],k);
        }
        splay(x);  return x;
    }
    node* getprev(node* x) { return gethelper(x, 1); }
    node* getnext(node* x) { return gethelper(x, 0); }

    void erase(node* x) {
        if (!root) return; 
        splay(x);
        node* l = x->c[0] ? getelement(x->c[0],1) : nullptr; 
        node* rs = x->c[1];
        if (!l && !rs) root = nullptr;
        else if (!l) root = rs, root->f = nullptr;
        else if (!rs) root = x->c[0], root->f = nullptr;
        else {
            // print(root); 
            l->c[1] = x->c[1]; if (rs) rs->f = l;
            x->c[0]->f = nullptr; root = x->c[0];
            splay(rs);
        }
    }
    node* lower_bound(T v) {
        if (!root) return nullptr;
        for (node* x = root, *ret = nullptr; ; ) {
            assert(x); 
            if (x->v >= v && (!ret || x->v <= ret->v)) ret = x;
            if (x->v >= v && x->c[0]) x = x->c[0];
            else if (x->v < v && x->c[1]) x = x->c[1];
            else {  splay(x); return ret;}
        }
    }
    node* upper_bound(T v) {
        if (!root) return nullptr;
        for (node* x = root, *ret = nullptr; ; ) {
            if (x->v > v && (!ret || x->v <= ret->v)) ret = x;
            if (x->v > v && x->c[0]) x = x->c[0];
            else if (x->v <= v && x->c[1]) x = x->c[1];
            else { splay(x); return ret;}
        }
    }
    node* kth(int k) {
        for (node* x = root; ; ) {
            int l = x->c[0] ? x->c[0]->siz + 1 : 1;
            if (l == k) { splay(x); return x; }
            else if (l < k) x = x->c[1], k -= l;
            else x = x->c[0];
        }
    }
    int getrank(T v) {
        if (!root || !getprev(lower_bound(v))) return 1;
        return root->c[0] ? root->c[0]->siz + 2 : 2;
    }
};