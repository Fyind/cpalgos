const double eps = 1e-13;
struct Point {
    double x, y;
    Point(double x=0, double y=0) : x(x), y(y) {}
};
typedef Point Vector;
Vector operator + (Vector a, Vector b) { return Vector(a.x + b.x, a.y + b.y); }
Vector operator - (Vector a, Vector b) { return Vector(a.x - b.x, a.y - b.y); }
Vector operator * (Vector a, double p) { return Vector(a.x*p, a.y*p); }
Vector operator / (Vector a, double p) { return Vector(a.x/p, a.y/p); }
bool operator < (const Point& a, const Point& b) {
    return a.x < b.x || (a.x == b.x && a.y < b.y);
}
int dcmp(double x) {
    if (fabs(x) < eps) return 0; else return x < 0 ? -1 : 1;
}
bool operator == (const Point& a, const Point& b) {
    return dcmp(a.x-b.x) == 0 && dcmp(a.y-b.y) == 0;
}
double Dot(Vector a, Vector b) { return a.x*b.x + a.y*b.y; }
double Length(Vector a) { return sqrt(Dot(a, a)); }
double Angle(Vector a, Vector b) { return acos(Dot(a,b) / Length(a) / Length(b)); }
double Cross(Vector a, Vector b) { return a.x*b.y - a.y*b.x; }
double Area2(Point a, Point b, Point c) { return Cross(b-a, c-a); }
Vector Rotate(Vector a, double rad) { return Vector(a.x*cos(rad) - a.y*sin(rad), a.x*sin(rad)+a.y*cos(rad)); }
Vector Normal(Vector a) { double L = Length(a); return Vector(-a.y/L, a.x/L); }

vector<Point> convexhull(vector<Point> &P) {
    vector<Point> h;
    sort(P.begin(), P.end()); P.erase(unique(P.begin(), P.end()), P.end());
    for (int i = 0;i < sz(P); ++i) {
        while (sz(h) > 1 && Cross(h.back()-h[sz(h)-2],P[i]-h[sz(h)-2]) +eps < 0) h.pop_back();
        h.push_back(P[i]);
    }
    int k = sz(h);
    for (int i = sz(P)-2;i >= 0; --i) {
        while (sz(h) > k && Cross(h.back()-h[sz(h)-2],P[i]-h[sz(h)-2]) +eps < 0) h.pop_back();
        h.push_back(P[i]);
    }
    if (!h.empty()) h.pop_back();
    return h;
}

Point GetLineIntersection(Point p, Vector v, Point q, Vector w) {
    return p + v*(Cross(w, p-q) / Cross(v, w));
}

double DistanceToLine(Point p, Point a, Point b) {
    Vector v1 = b-a, v2 = p-a;
    return fabs(Cross(v1, v2)) / Length(v1); // 不取绝对值是有向距离
}

double DistanceToSegment(Point p, Point a, Point b) {
    if (a == b) return Length(p-a);
    Vector v1 = b-a, v2 = p-a, v3 = p-b;
    if (dcmp(Dot(v1, v2)) < 0) return Length(v2);
    else if (dcmp(Dot(v1, v3)) > 0) return Length(v3);
    else return fabs(Cross(v1,v2)) / Length(v1);
}

Point GetLineProjection(Point p, Point a, Point b) {
    Vector v = b-a;
    return a+v*(Dot(v, p-a) / Dot(v, v));
}

bool SegmentProperIntersection(Point a1, Point a2, Point b1, Point b2) { // 不包括端点,重合
    double c1 = Cross(a2-a1, b1-a1), c2 = Cross(a2-a1, b2-a1),
           c3 = Cross(b2-b1, a1-b1), c4 = Cross(b2-b1, a2-b1);
    return dcmp(c1)*dcmp(c2) < 0 && dcmp(c3)*dcmp(c4) < 0;
}

bool OnSegment(Point p, Point a1, Point a2) { // 不包括端点
    return dcmp(Cross(a1-p, a2-p)) == 0 && dcmp(Dot(a1-p, a2-p)) < 0;
}

 
double PolygonArea(vector<Point> &P) { // following untest
    double area = 0;
    for (int i = 1;i < sz(P); ++i) {
        area += Cross(P[i]-P[0], P[(i+1)%sz(P)]-P[0]);
    }
    return abs(area/2); // directed without abs
}
 
int isPointInPolygon(Point p, vector<Point> &P) {
    int wn = 0;
    int n = sz(P);
    for (int i = 0;i < n; ++i) {
        if (OnSegment(p, P[i], P[(i+1)%n])) return -1; // on border
        int k = dcmp(Cross(P[(i+1)%n]-P[i], p-P[i]));
        int d1 = dcmp(P[i].y-p.y);
        int d2 = dcmp(P[(i+1)%n].y-p.y);
        if (k > 0 && d1 <= 0 && d2 > 0) wn++;
        if (k < 0 && d2 <= 0 && d1 > 0) wn--;
    }
    if (wn != 0) return 1; // inside
    return 0; // outside
}
 
// ball
double torad(double deg) {
    return deg/180 * acos(-1); 
}
 
// change latitude,langtitude(degree) to (x,y,z) 
void get_coord(double R, double lat, double lng, double &x, double &y, double &z) {
    lat = torad(lat);
    lng = torad(lng);
    x = R*cos(lat)*cos(lng);
    y = R*cos(lat)*sin(lng);
    z = R*sin(lat);
}
