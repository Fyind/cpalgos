ll Cross(Vector a, Vector b) { return a.x*b.y - a.y*b.x; }
int n, m, T;
vector<Point> P;
bool up(Point a){
    return a.y > 0 || (a.y == 0 && a.x >= 0);
}
sort(P.begin(), P.end(), [&](auto a,auto b) {
    if (up(a) != up(b)) return up(a) > up(b);
        return Cross(a, b) > 0;
});