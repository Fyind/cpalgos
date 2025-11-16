template<class It,class Func,class T=typename iterator_traits<It>::value_type>
struct ST {
    vector<vector<T>> M; Func f; // f=lambda
    ST() {}
    #define log2_floor(i) (bit_width((unsigned long)i) - 1)
    ST(It l, It r, Func f) :
         M(log2_floor(distance(l,r)) + 1, vector<T>(distance(l,r))), f(f) {
        for (auto i = 0;i < sz(M[0]); ++i) M[0][i] = *(l+i); 
        for (int j = 1;j < sz(M); ++j) for (int i = 0;i+(1<<j)-1 < sz(M[0]); ++i) 
            M[j][i] = f(M[j-1][i], M[j-1][i+(1<<(j-1))]);
    }
    inline T get(int l, int r) {
        if (l > r) return T{}; // index from 0
        int k = log2_floor(r - l + 1);
        return f(M[k][l],M[k][r-(1<<k)+1]);
    }
    // ST st(A.begin(), A.end(),[](auto a,auto b) { return max(a,b); });
    // get(x,y) = max(A[x,y])
};