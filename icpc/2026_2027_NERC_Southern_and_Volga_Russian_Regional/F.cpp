/*
 Code by: Algorillas
 Created: 2026.11.26 11:28:16
*/

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())

const int INF = 0x3f3f3f3f3f3f3f3f;
const int MOD = 1e9 + 7;

vector<int> mn, mx, bs;

void upd(int b, int o, int l, int r, int p, int vmn, int vmx) {
  if (l == r) {
    mn[b + o] = vmn, mx[b + o] = vmx;
    return;
  }
  int m = (l + r) / 2;
  if (p <= m)
    upd(b, 2 * o, l, m, p, vmn, vmx);
  else
    upd(b, 2 * o + 1, m + 1, r, p, vmn, vmx);
  mn[b + o] = min(mn[b + 2 * o], mn[b + 2 * o + 1]);
  mx[b + o] = max(mx[b + 2 * o], mx[b + 2 * o + 1]);
}

int qmin(int b, int o, int l, int r, int ql, int qr) {
  if (qr < l || r < ql) return INF;
  if (ql <= l && r <= qr) return mn[b + o];
  int m = (l + r) / 2;
  return min(qmin(b, 2 * o, l, m, ql, qr),
             qmin(b, 2 * o + 1, m + 1, r, ql, qr));
}

int findLast(int b, int o, int l, int r, int qr, int thr) {
  if (l > qr || mx[b + o] < thr) return -1;
  if (l == r) return l;
  int m = (l + r) / 2;
  int res = findLast(b, 2 * o + 1, m + 1, r, qr, thr);
  if (res != -1) return res;
  return findLast(b, 2 * o, l, m, qr, thr);
}

int gn;
vector<int> g;

void gset(int p, int v) {
  for (g[p += gn] = v; p > 1; p >>= 1) g[p >> 1] = min(g[p], g[p ^ 1]);
}

int gquery(int l, int r) {
  int res = INF;
  for (l += gn, r += gn + 1; l < r; l >>= 1, r >>= 1) {
    if (l & 1) res = min(res, g[l++]);
    if (r & 1) res = min(res, g[--r]);
  }
  return res;
}

void solve() {
  int n, q;
  cin >> n >> q;

  vector<int> col(n + 1), par(n + 1, 0), w(n + 1, 0);
  for (int i = 1; i <= n; ++i) cin >> col[i];
  for (int i = 2; i <= n; ++i) cin >> par[i];
  for (int i = 2; i <= n; ++i) cin >> w[i];

  vector<array<int, 3>> qs(q);
  for (auto& [t, v, x] : qs) {
    cin >> t >> v;
    x = 0;
    if (t == 1) cin >> x;
  }

  vector<int> dep(n + 1, 0), sub(n + 1, 1), tin(n + 1, 0), tout(n + 1, 0),
      nxt(n + 1, 0);
  for (int i = 2; i <= n; ++i) dep[i] = dep[par[i]] + w[i];
  for (int i = n; i >= 2; --i) sub[par[i]] += sub[i];

  tin[1] = 0, nxt[1] = 1;
  for (int i = 2; i <= n; ++i) {
    tin[i] = nxt[par[i]];
    nxt[par[i]] += sub[i];
    nxt[i] = tin[i] + 1;
  }

  vector<int> vertAt(n);
  for (int i = 1; i <= n; ++i)
    tout[i] = tin[i] + sub[i] - 1, vertAt[tin[i]] = i;

  vector<vector<int>> T(n + 1);
  for (int i = 1; i <= n; ++i) T[col[i]].push_back(tin[i]);
  for (auto& [t, v, x] : qs)
    if (t == 1) T[x].push_back(tin[v]);

  bs.assign(n + 2, 0);
  for (int c = 1; c <= n; ++c) {
    sort(all(T[c]));
    T[c].erase(unique(all(T[c])), T[c].end());
    bs[c + 1] = bs[c] + 4 * sz(T[c]) + 1;
  }

  mn.assign(bs[n + 1], INF);
  mx.assign(bs[n + 1], -1);

  auto posOf = [&](int c, int v) {
    return (int)(lower_bound(all(T[c]), tin[v]) - T[c].begin());
  };

  auto setActive = [&](int c, int v, bool on) {
    upd(bs[c], 1, 0, sz(T[c]) - 1, posOf(c, v), on ? dep[v] : INF,
        on ? tout[v] : -1);
  };

  gn = n;
  g.assign(2 * gn, INF);

  auto recompute = [&](int x) {
    int c = col[x];
    int l = upper_bound(all(T[c]), tin[x]) - T[c].begin();
    int r = (int)(upper_bound(all(T[c]), tout[x]) - T[c].begin()) - 1;

    int m = l <= r ? qmin(bs[c], 1, 0, sz(T[c]) - 1, l, r) : INF;
    gset(tin[x], m >= INF ? INF : m - dep[x]);
  };

  auto nearestAnc = [&](int c, int v) {
    int p = posOf(c, v);
    int r = findLast(bs[c], 1, 0, sz(T[c]) - 1, p - 1, tin[v]);
    return r < 0 ? 0ll : vertAt[T[c][r]];
  };

  for (int i = 1; i <= n; ++i) setActive(col[i], i, true);
  for (int i = 1; i <= n; ++i) recompute(i);

  for (auto& [t, v, x] : qs) {
    if (t == 2) {
      int res = gquery(tin[v], tout[v]);
      cout << (res >= INF ? -1 : res) << '\n';
      continue;
    }

    int a = col[v];
    if (a == x) continue;

    setActive(a, v, false);
    gset(tin[v], INF);

    int u = nearestAnc(a, v);
    if (u) recompute(u);

    col[v] = x;
    setActive(x, v, true);
    u = nearestAnc(x, v);

    if (u) recompute(u);

    recompute(v);
  }
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(NULL);
  cout.tie(NULL);
  solve();
  return 0;
}