#include <bits/stdc++.h>
using namespace std;
#define _ <<" "<<
#define sz(x) ((int) (x).size())
typedef pair<int, int> pii;
typedef long long ll;
const int maxn = 3e5 + 5;


int n, m, T;
ll h[maxn], ans;
int cnt[maxn], vis[maxn];
vector<pair<int,ll>> G[maxn];

void count(int x, int fa) {
    cnt[x] = 1;
    for (auto [v, len] : G[x]) if (v != fa && !vis[v]) {
        count(v, x);
        cnt[x] += cnt[v];
    }
}

int getCent(int x,int fa, int sum) {
    for (auto [v, len] : G[x]) if (v != fa && !vis[v]) {
        if (cnt[v] > sum/2) return getCent(v, x, sum);
    }
    return x;
}

void getval(vector<pair<ll,ll>> &A, int x, int fa, ll dis) {
    A.push_back({x, dis});
    for (auto [v, len] : G[x]) if (v != fa && !vis[v]) {
        getval(A, v, x, dis + len);
    }
}

void doit(int x) {
    vector<pair<ll,ll>> A;
    for (auto [v, len]: G[x]) if (!vis[v]) {
        getval(A, v, x, len);
    }
    vector<pair<ll,int>> B; // i, dis, b/c
    B.push_back({h[x], -x});
    B.push_back({h[x], x});
    for (auto [v, dis] : A) {
        B.push_back({h[v] - dis, -v});
        B.push_back({h[v] + dis, v});
    }
    sort(B.begin(), B.end(), [](auto a, auto b) {
        if (a.first == b.first) return a.second > b.second;
        return a.first < b.first;
    });
   
    ll mn = INT_MAX;
    for (auto [a, b] : B) {
        int v = abs(b);
        if (b < 0) {
            ans = max(ans, h[v] - mn);
        } else {
            mn = min(mn, h[v]);
        }
    }
}

void solve(int x) {
    vis[x] = 1; doit(x);
    for (auto [v, len] : G[x]) if (!vis[v]) {
        count(v, x);
        int rt = getCent(v, x, cnt[x]);
        solve(rt);
    }
}

void run_case() {
    cin >> n;
    for (int i = 1;i <= n; ++i) {
        cin >> h[i];
        G[i].clear();
        vis[i] = 0;
    }
    ans = 0;
    for (int i = 1;i < n; ++i) {
        int x,y; ll w;
        cin >> x >> y >> w;
        G[x].push_back({y, w});
        G[y].push_back({x, w});
    }
    count(1, 0);
    int rt = getCent(1, 0, cnt[1]);
    solve(rt);
    cout << ans << endl;
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin >> T;
    while (T--) run_case();
    return 0;
}