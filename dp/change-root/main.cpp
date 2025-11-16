struct Node {
    ll h, d, p;
};
 
vector<pair<int,ll>> G[maxn];
 
typedef Node T;
static T zero = {0, 0, 0};
 
T f[maxn], g[maxn];
 
// f(x) = ti(x, addt(fi(x,v1), fi(x,v2)...))
T calc(int x, T gx) {
    return {gx.h, gx.d, gx.p};
}
 
T addt(T a, int x, pair<int,ll> e) {
    auto [v, len] = e;
    return {max(a.h, f[v].h + len), 
      max(a.d, max(f[v].d, a.h + f[v].h + len)),
      max(a.p, a.h + f[v].h + len)};
}
 
struct dsqueue {
	struct operation { int x; pair<int,ll> v; };
	struct dat {
		vector<T> a = {zero};
		T query() { return a.back(); }
		void undo() { a.pop_back(); }
		void apply(operation o) { a.push_back(addt(a.back(), o.x, o.v)); }
	};
	dat ds;
	vector<pair<int, operation>> a;
	int cnt = 0;
	dsqueue() {}
	void pop() {
		if (!cnt) {
			cnt = (int)a.size();
			reverse(a.begin(), a.end());
			for (auto& [t, o]: a)
			ds.undo(), t = 0;
			for (auto& [t, o]: a)
			ds.apply(o);
		}
		deque<operation> b[2];
		for (int t : {1, 0}) {
			for (int i = 0; !t ? i < (cnt & -cnt) : a.back().first; i++) {
			b[t].push_front(a.back().second);
			a.pop_back();
			ds.undo();
			}
		}
		for (int t : {1, 0}) {
			for (auto& o: b[t]) {
			ds.apply(o);
			a.emplace_back(t, o);
			}
		}
		cnt--;
		ds.undo();
		a.pop_back();
	}
	void push(operation o) {
		a.emplace_back(1, o);
		ds.apply(o);
	}
};
 
void dfs1(int x, int fa) {
    g[x] = zero;
    for (auto [v,len] : G[x]) if (v != fa) {
        dfs1(v, x);
        g[x] = addt(g[x], x, {v,len});
    }
    f[x] = calc(x, g[x]);
}
 
void dfs(int x, int fa, ll lf) {
    vector<ll> vec;
    for (auto [v, len] : G[x]) {
        if(v != fa) vec.push_back(f[v].h + len);
        else vec.push_back(f[fa].h + lf);
    }
    sort(vec.begin(), vec.end(), greater<>());
    if (sz(vec) >= 4) {
        ans = max(ans, vec[0] + vec[1] + vec[2] + vec[3]);
    }
    if (sz(vec) >= 3) {
        ans = max(ans, vec[0] + vec[1] + vec[2]);
    }
    ans = max(ans, f[x].d);
    dsqueue q;
    for (auto [v, len] : G[x]) if (v != fa) q.push({x, {v,len}});
    if (fa) q.push({x, {fa, lf}});
    for (auto [v, len] : G[x]) if (v != fa) {
        q.pop();
        T tfv = f[v], tgv = g[v];
        g[x] = q.ds.query();
        f[x] = calc(x, g[x]);
		ans = max(ans, f[x].p + len*2 + f[v].p);
        ans = max(ans, f[x].d + f[v].d + len*2);
        g[v] = addt(g[v], v, {x,len});
        f[v] = calc(v, g[v]);
        dfs(v, x, len);
        f[v] = tfv; g[v] = tgv;
        q.push({x, {v, len}});
    }
}