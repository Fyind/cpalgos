#include <bits/stdc++.h>
using namespace std;
#define _ <<" "<<
#define sz(x) ((int) (x).size())
typedef pair<int, int> pii;
typedef long long ll;
const int maxn = 2e3 + 5;
const ll oo = 1e18;
inline int read() {
    int x = 0; char ch = 0, w = 0;
    while(!isdigit(ch)) {w |= ch == '-'; ch=getchar();}
    while(isdigit(ch)) x = (x<<3) + (x<<1) + (ch^48), ch=getchar();
    return w ? -x : x;
}
int n, m;
vector<int> G[maxn];
ll dp[maxn][maxn][2], cnt[maxn], val[maxn];

void dfs(int x) {
    dp[x][1][0] = 0;
    dp[x][0][1] = val[x];
    cnt[x] = 1;
    for (int i = 1;i <= sz(G[x]); ++i) {
        int v = G[x][i-1];
        dfs(v);
        vector<ll> ans0(cnt[x]+cnt[v]+1, oo),ans1(cnt[x]+cnt[v]+1, oo);
        for (int j = 0;j <= cnt[x]; ++j) {
            for (int k = 0;k <= cnt[v]; ++k) {
                ans0[j+k] = min(ans0[j+k], dp[x][j][0] + min(dp[v][k][0], dp[v][k][1]));
                ans1[j+k] = min(ans1[j+k], dp[x][j][1] + min(dp[v][k][0], dp[v][k][1] + val[v]));
            }
        }
        cnt[x] += cnt[v]; // important
        for (int j = 0;j <= cnt[x]; ++j)
            dp[x][j][0] = ans0[j], dp[x][j][1] = ans1[j];
    }
}

int T;

int main() {
    T = read();
    while (T--) {
        n = read();
        for (int i = 1;i <= n; ++i) {
            G[i].clear();
        }

        
        for (int i = 2, x;i <= n; ++i) {
            x = read();
            G[x].push_back(i);
        }
        for (int i = 1;i <= n; ++i) {
            val[i] = read();
        }
        for(int i=0;i<=n;i++){
            for(int j=0;j<=n;j++){
                dp[i][j][0]=dp[i][j][1]=oo;
            }
        }
        dfs(1);
        // cout << dp[4][0][1] << endl;
        // cout << dp[5][0][1] << endl;
        for (int i = 0;i <= n; ++i) {
           printf("%lld ", min(dp[1][i][1],dp[1][i][0]));
        }
        putchar('\n');
    }
    return 0;
}