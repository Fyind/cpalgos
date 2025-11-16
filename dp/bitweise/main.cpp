int seti(int mask, int i) {
    return mask | (1<<(i-1));
}
int deli(int mask, int i) {
    return mask & (~(1<<(i-1)));
}
int hasi(int mask, int i) {
    return mask & (1<<(i-1));
}

int toint(string s) {
    int k = 1; int ret = 0;
    for (int i = (int)s.length()-1;i >= 0; --i) {
        ret += (s[i] - '0') * k;
        k *= 2;
    }
    return ret;
}

// count number of 1 bit
__builtin_popcount(x)