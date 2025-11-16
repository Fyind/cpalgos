typedef int T;
static T zero = 0;

T f[maxn], g[maxn];

// f(x) = calc(x, addt(fi(x,v1), fi(x,v2)...))
T calc(int x, T gx) {
    return max(1, gx);
}

T addt(T a, int x, int v) {
    return max(a, 1 + f[v]);
}
 
struct dsqueue {
	struct operation { int x, v; };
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
    for (auto v : G[x]) if (v != fa) {
        dfs1(v, x);
        g[x] = addt(g[x], x, v);
    }
    f[x] = calc(x, g[x]);
}

void dfs(int x, int fa) {
    ans[x] = f[x];
    dsqueue q;
    for (auto v : G[x]) if (v != fa) q.push({x, v});
    if (fa) q.push({x, fa});
    for (auto v : G[x]) if (v != fa) {
        q.pop();
        T tfv = f[v], tgv = g[v];
        g[x] = q.ds.query();
        f[x] = calc(x, g[x]);
        g[v] = addt(g[v], v, x);
        f[v] = calc(v, g[v]);
        dfs(v, x);
        f[v] = tfv, g[v] = tgv;
        q.push({x, v});
    }
}