#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int, int>
#define fi first
#define se second

#define TASK "A"
// g++ -O2  A.cpp -o A && ./A

int a, b, M;

int mul(int x, int y) {
  int res = 0;

  while (y > 0) {
    if (y % 2 != 0) res = (res + x) % M;
    x = (x << 1) % M;
    y >>= 1;
  }

  return res;
}

int gcd(int a, int b) {
  if (a < b) swap(a, b);
  return b == 0 ? a : gcd(b, a % b);
}

namespace SUB1 {
int f[51];

void solve() {
  f[0] = f[1] = 1;
  for (int i = 2; i <= 50; ++i) f[i] = (f[i - 1] + f[i - 2]);

  cout << gcd(f[a - 1], f[b - 1]) % M << '\n';
}
}  // namespace SUB1

namespace SUB2 {
struct Matrix {
  vector<vector<int>> mtx;

  Matrix(int r = 0, int c = 0) { mtx.assign(r, vector<int>(c, 0)); }
};

Matrix mulMtx(const Matrix& x, const Matrix& y) {
  int r = x.mtx.size(), c = y.mtx[0].size(), m = y.mtx.size();
  Matrix res(r, c);

  for (int i = 0; i < r; ++i) {
    for (int j = 0; j < c; ++j) {
      for (int k = 0; k < m; ++k)
        res.mtx[i][j] = (res.mtx[i][j] + mul(x.mtx[i][k], y.mtx[k][j]) % M) % M;
    }
  }

  return res;
}

Matrix identity(int n) {
  Matrix res(n, n);
  for (int i = 0; i < n; ++i) res.mtx[i][i] = 1 % M;
  return res;
}

Matrix powMtx(const Matrix& x, int p) {
  if (p == 0) return identity(x.mtx.size());

  Matrix half = powMtx(x, p / 2);
  Matrix res = mulMtx(half, half);
  if (p & 1) res = mulMtx(res, x);

  return res;
}

void solve() {
  Matrix base(2, 2);
  base.mtx = {{1, 1}, {1, 0}};

  cout << powMtx(base, gcd(a, b)).mtx[0][1] << '\n';
}
}  // namespace SUB2

void solve() {
  cin >> a >> b >> M;

  int mx = max({a, b, M});

  if (mx <= 50) {
    SUB1::solve();
  } else {
    SUB2::solve();
  }
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(NULL);
  cout.tie(NULL);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  solve();
  return 0;
}