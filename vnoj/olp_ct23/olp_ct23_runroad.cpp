#include <bits/stdc++.h>
#define int long long
#define TASK "A"
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 2e5 + 0307;

int n, t;
int a[MAXN];
vector<vector<int>> adj;

namespace SUB1 {
const int LOG = 8;

struct Tree {
  int n;

  vector<vector<int>> adj, par, maxx;
  vector<int> d;

  Tree(int n, const vector<vector<int>>& g) {
    adj = g;
    this->n = n;
    d.assign(n + 1, 0);
    par.assign(n + 1, vector<int>(LOG + 1, 0));
    maxx.assign(n + 1, vector<int>(LOG + 1, 0));
    prepare();
  }

  void dfs(int x, int p) {
    par[x][0] = p;
    maxx[x][0] = a[x];

    for (int g : adj[x]) {
      if (g == p) continue;
      d[g] = d[x] + 1;
      dfs(g, x);
    }
  }

  void prepare() {
    dfs(1, 0);

    for (int j = 1; j <= LOG; j++) {
      for (int i = 1; i <= n; i++) {
        int mid = par[i][j - 1];
        par[i][j] = par[mid][j - 1];
        maxx[i][j] = max(maxx[i][j - 1], maxx[mid][j - 1]);
      }
    }

    d[0] = -1;
  }

  int getLCA(int u, int v) {
    if (d[u] < d[v]) swap(u, v);

    for (int j = LOG; j >= 0; j--) {
      if (d[par[u][j]] >= d[v]) u = par[u][j];
    }

    if (u == v) return u;

    for (int j = LOG; j >= 0; j--) {
      if (par[u][j] == par[v][j]) continue;

      u = par[u][j];
      v = par[v][j];
    }

    return par[u][0];
  }

  int getDist(int u, int v) {
    int p = getLCA(u, v);
    return d[u] + d[v] - 2 * d[p];
  }

  int climb(int u, int cnt) {
    int res = 0;

    for (int j = 0; j <= LOG; j++) {
      if ((cnt >> j) & 1) {
        res = max(res, maxx[u][j]);
        u = par[u][j];
      }
    }

    return res;
  }

  int getMax(int u, int v) {
    int p = getLCA(u, v);
    return max({climb(u, d[u] - d[p]), climb(v, d[v] - d[p]), a[p]});
  }
};

int dist[205][205], height[205][205];

void solve() {
  Tree tree(n, adj);

  for (int x = 1; x <= n; ++x) {
    for (int y = 1; y <= n; ++y) {
      dist[x][y] = tree.getDist(x, y);
      height[x][y] = tree.getMax(x, y);
    }
  }

  int ans = 0;
  for (int x = 1; x <= n; ++x) {
    for (int y = x + 1; y <= n; ++y) {
      for (int z = y + 1; z <= n; ++z) {
        int h = max({height[x][y], height[y][z], height[z][x]});
        if (h != t) continue;

        ans = (ans + dist[x][y] + dist[y][z] + dist[z][x]) % MOD;
      }
    }
  }

  cout << ans << '\n';
}

};  // namespace SUB1

namespace SUB2 {

void solve() {}
}  // namespace SUB2

namespace SUB3 {

void solve() {}
}  // namespace SUB3

int32_t main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0);
  cout.tie(0);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  cin >> n >> t;
  adj.assign(n + 1, vector<int>());
  for (int i = 1; i <= n; ++i) cin >> a[i];

  for (int i = 1; i < n; ++i) {
    int u, v;
    cin >> u >> v;
    adj[u].push_back(v);
    adj[v].push_back(u);
  }

  if (n <= 200) {
    SUB1::solve();
    return 0;
  }

  int maxH = *max_element(a + 1, a + n + 1);
  if (t == 2 && maxH <= 2) {
    SUB2::solve();
    return 0;
  }

  SUB3::solve();

  return 0;
}
