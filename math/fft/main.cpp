typedef double ld;
const ld PI = acos((ld)-1);

struct cp {
    ld x, y;
    cp(ld x=0, ld y=0) : x(x),y(y) {}
    cp operator + (const cp &c) const {
        return cp(x+c.x, y+c.y);
    }  
    cp operator - (const cp &c) const {
        return cp(x-c.x, y-c.y);
    }
    cp operator * (const cp &c) const {
        return cp(x*c.x - y*c.y, x*c.y + y*c.x);
    }
    cp conj() const {
        return cp(x, -y);
    }
};


void fft(vector<cp> &a, int len, int op) {
    while (sz(a) < len) a.push_back(cp(0,0));
    vector<int> R(len);
    R[0] = 0;
    for (int i = 1;i < len; ++i) {
        R[i] = (R[i>>1]>>1) + (i&1)*(len>>1);
        if (i < R[i]) swap(a[i], a[R[i]]);
    }
    vector<cp> w(len/2); w[0] = cp(1,0);
    for (int n = 2; n <= len; n <<= 1) {
        cp wt = cp(cos(2*PI*op/n), sin(2*PI*op/n));
        for (int k = 1;k < n/2; ++k) {
            if (k % 2) w[k] = w[k>>1] * w[k>>1] * wt;
            else w[k] = w[k>>1] * w[k>>1];
        }
        for (int i = 0; i < len; i += n) {
            int po = i + (n>>1);
            for (int k = 0; k < n/2; ++k) {
                auto t = a[i+k];
                a[i + k] = t + w[k] * a[po + k];
                a[po + k] = t - w[k] * a[po + k]; 
            }
        }
    }
    if (!~op) 
        for (int i = 0;i < len; ++i) a[i].x /= len;
}

vector<cp> convolution(vector<cp>& a, vector<cp>& b) {
    int len = 1;
    int lans = sz(a) + sz(b) - 1;
    while (len < lans) len <<= 1;
    fft(a, len, 1);
    fft(b, len, 1);
    vector<cp> ret(lans);
    for (int i = 0;i < len; ++i) a[i] = a[i] * b[i];
    fft(a, len, -1);
    for (int i = 0;i < lans; ++i) ret[i] = a[i];
    return ret;
}