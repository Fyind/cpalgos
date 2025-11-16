struct Persistable_SegTree {
    struct data {
        ll minv, cnt;
    };  
    struct lztag {
        int v;
    };
    typedef int T;
    typedef int Lz;

    #define M ((L+R)>>1)

    int LEFT, RIGHT;  // 维护的区间范围
    vector<T> sumv; // 维护的值 ,=

    vector<Lz> tag; // 懒标记
    vector<int> ls, rs;
    vector<int> raw; // 离散化数组
    // 四种操作
    T add(T a, T b,int L, int R) {   // merge data with data
        return a + b;
    } 
    T addt(T a, Lz b, int o, int l, int r) { // merge data with tag
        if (!raw.empty()) l = raw[l], r = raw[r];
        if (b == INT_MAX) return a;
        return (r-l+1) *1ll * b;
    }
    Lz addtt (Lz a, Lz b) { // merge tag with tag
        if (b == INT_MAX) return a;
        return b;
    }

    T zeroT = 0;
    Lz zeroLz = INT_MAX; // 懒标记的零状态
    vector<int> his, ver;
    
    Persistable_SegTree(int left, int right) : LEFT(left), RIGHT(right), sumv(1), tag(1), ls(1), rs(1), his(1), ver(1) {}
    Persistable_SegTree(vector<int>& raw) : LEFT(1), RIGHT(sz(raw)-1), sumv(1), tag(1), ls(1), rs(1), raw(raw), his(1), ver(1) {}

    inline int getpos(int x) {
        return lower_bound(raw.begin(), raw.end(), x) - raw.begin();
    }

    inline void pushdown(int o, int L, int R) {
        if (L != R) newnode(o);
        if (L == R || tag[o] == zeroLz) return;
        sumv[ls[o]] = addt(sumv[ls[o]], tag[o],o, L, M);
        sumv[rs[o]] = addt(sumv[rs[o]], tag[o],o, M+1, R);
        tag[ls[o]] = addtt(tag[ls[o]], tag[o]);
        tag[rs[o]] = addtt(tag[rs[o]], tag[o]);
        tag[o] = zeroLz; 
    }

    inline void newnode(int o) {
        if (!ls[o]){
            ls[o] = addnode(ver[o]); rs[o] = addnode(ver[o]);
        } else if (ver[ls[o]] != ver[o]) {
            ls[o] = addnode(ver[o], ls[o]);
            rs[o] = addnode(ver[o], rs[o]);
        }
    }

    inline int addnode(int v, int o=-1) {
        sumv.push_back(zeroT);
        tag.push_back(zeroLz);
        ls.push_back(0);
        rs.push_back(0);
        ver.push_back(v);
        if (o != -1) {
            sumv.back() = sumv[o];
            tag.back() = tag[o];
            ls.back() = ls[o];
            rs.back() = rs[o];
        }
        return sz(sumv)-1;
    }
	// tim version based on, c: create new version
    inline void update(int x, int y, Lz val,int tim=-1,bool c = true, int o=0, int L=1, int R=-1) {
        if (R == -1) {
            L = LEFT; R = RIGHT; 
            if (!raw.empty()) x = getpos(x)+1, y = getpos(y); 
        }
        if (x <= L && R <= y) sumv[o] = addt(sumv[o], val,o, L, R), tag[o] = addtt(tag[o], val);
        else {
            if (L == LEFT && R == RIGHT) {
                if (tim == -1) tim = sz(his)-1;
                if (c) {
                    o = addnode(sz(his), his[tim]);
                    his.push_back(o);    
                } else o = his[tim];
            }
            pushdown(o, L, R);
            if (x <= M) update(x, y, val,tim,c, ls[o], L, M);
            if (y > M) update(x, y, val,tim,c, rs[o], M+1, R);
            sumv[o] = add(sumv[ls[o]], sumv[rs[o]],L,R); 
        }
    }

    inline T query(int x=-1, int y=-1,int tim=-1,bool c=true,  int o=0, int L=1, int R=-1) {
        if (R == -1) {
            L = LEFT; R = RIGHT; 
            if (x==-1) x=LEFT,y=RIGHT; 
            else if (!raw.empty()) x = getpos(x)+1, y = getpos(y); 
        }
         if (L == LEFT && R == RIGHT) {
            if (tim == -1) tim = sz(his)-1;
            if (c) {
                o = addnode(sz(his), his[tim]);
                his.push_back(o);    
            } else o = his[tim];
        }
        pushdown(o, L, R);
        if (x <= L && R <= y) return sumv[o];
        else if (x <= M && y > M) return add(query(x, M, ls[o], L, M), query(M+1, y, rs[o], M+1, R),L,R);
        else if (x <= M)  return query(x, y, tim,c, ls[o], L, M);
        else return query(x, y, tim,c, rs[o], M+1, R); 
    }
};