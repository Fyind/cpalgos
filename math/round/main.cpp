ll up(ll a, ll b) {
    if (a % b == 0) return a/b;
    if ((a^b) < 0) return a/b;
    else return a/b+1;
}

ll down(ll a, ll b) {
    if (a % b == 0) return a/b;
    if ((a^b) < 0) return a/b-1;
    else return a/b;
}