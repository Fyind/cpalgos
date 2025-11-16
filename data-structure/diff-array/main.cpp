template<typename T>
struct Darray {
    int n;
    vector<T> A;
    Darray(int n=0) : n(n), A(n+2) {}

    void add(int l,int r, T v=1) {
        if (l > r) return;
        A[l] += v;
        A[r+1] -= v;
    } 

    void calc() {
        for (int i = 1;i <= n; ++i) {
            A[i] += A[i-1];
        }
    }

    T& operator[] (int i) {
        return A[i];
    }
};