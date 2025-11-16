struct SegTree {

    struct data {
        int v;
    };  
    struct lztag {
        int v;
    };

    typedef ll T;
    typedef ll Lz;

    #define M ((L+R)>>1)
    #define lson (o<<1)
    #define rson (o<<1|1)

    int LEFT, RIGHT;  // 维护的区间范围
    vector<T> sumv; // 维护的值
    vector<Lz> tag; // 懒标记
    vector<bool> islazy;
    
    // 四种操作
    T add(T a, T b) {   // merge data with data
        return min(a,b);
    } 
    T addt(T a, Lz b, int l, int r) { // merge data with tag
        return a + b;
    }
    Lz addtt (Lz a, Lz b) { // merge tag with tag
        return a + b;
    }
    
    SegTree(vector<T> &arr, int left, int right) 
        : LEFT(left), RIGHT(right), sumv(right<<2), tag(right<<2), islazy(right<<2) { 
        build(arr, 1, LEFT, RIGHT);
    }

    inline void build(vector<T> &A, int o=1, int L=1, int R=-1) {
        if (R == -1) {L = LEFT; R = RIGHT;}
        if (L == R) sumv[o] = A[L];
        else {
            build(A, lson, L, M);
            build(A, rson, M+1, R);
            sumv[o] = add(sumv[lson], sumv[rson]);
        }
    }

    inline void mergetag(int o, Lz val) {
        if (!islazy[o]) tag[o] = val, islazy[o] = 1;
        else tag[o] = addtt(tag[o], val);
    }
    
    inline void pushdown(int o, int L, int R) {
        if (L == R || !islazy[o]) return;
        sumv[lson] = addt(sumv[lson], tag[o], L, M);
        sumv[rson] = addt(sumv[rson], tag[o], M+1, R);
        mergetag(lson, tag[o]);
        mergetag(rson, tag[o]);
        islazy[o] = 0;
    }
	// max positon in [L,R] that fullfills function v, else return -1
    template<typename valid>
    int lowerbound(int x, valid v , int o=1, int L=1, int R=-1) {
        if (R == -1) {L = LEFT; R = RIGHT;}
        if (L >= x && v(sumv[o])) return R;
        if (L == R) return -1;
        else {
            pushdown(o, L, R);
            int lr = -1, rr = -1;
            if (x <= M) lr = lowerbound(x, v, lson, L, M);
            if (x > M || lr == M) rr = lowerbound(x, v, rson, M+1, R);
            return max(lr, rr);
        }
    }
    
    inline void update(int x, int y, Lz val, int o=1, int L=1, int R=-1) {
        if (R == -1) {L = LEFT; R = RIGHT;}
        if (x <= L && R <= y) sumv[o] = addt(sumv[o], val, L, R), mergetag(o, val);
        else {
            pushdown(o, L, R);
            if (x <= M) update(x, y, val, lson, L, M);
            if (y > M) update(x, y, val, rson, M+1, R);
            sumv[o] = add(sumv[lson], sumv[rson]); 
        }
    }

    inline T query(int x, int y, int o=1, int L=1, int R=-1) {
        if (R == -1) {L = LEFT; R = RIGHT;}
        pushdown(o, L, R);
        if (x <= L && R <= y) return sumv[o];
        else if (x <= M && y > M) return add(query(x, M, lson, L, M), query(M+1, y, rson, M+1, R));
        else if (x <= M)  return query(x, y, lson, L, M);
        else return query(x, y, rson, M+1, R); 
    }
};