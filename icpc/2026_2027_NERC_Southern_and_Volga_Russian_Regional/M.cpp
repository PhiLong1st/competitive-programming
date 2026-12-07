/*
 Code by: Algorillas
 Created: 2026.11.26 11:28:03
*/

#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define sz(x) ((int)(x).size())

const int INF = 0x3f3f3f3f3f;
const int MOD = 998244353;

void solve() {
  int n, k;
  string s;
  cin >> n >> k >> s;

  if (k == 0) {
    cout << 1;
    return;
  }

  int c = count(all(s), '1'), z = n - c;
  string asc = string(z, '0') + string(c, '1');
  string desc = string(c, '1') + string(z, '0');

  int X = k + 2, Y = k + 1, Z = k + 1;
  auto id = [&](int a, int b, int d) { return (a * Y + b) * Z + d; };

  vector<int> cur(X * Y * Z, 0), nxt(X * Y * Z, 0);
  cur[id(0, 0, 0)] = 1;

  for (int i = 0; i < n; ++i) {
    int la = min(i, k + 1), lb = min(i, k), ld = min(i, k);
    int na = min(i + 1, k + 1), nb = min(i + 1, k), nd = min(i + 1, k);

    for (int a = 0; a <= na; ++a)
      for (int b = 0; b <= nb; ++b)
        for (int d = 0; d <= nd; ++d) nxt[id(a, b, d)] = 0;

    for (int a = 0; a <= la; ++a) {
      for (int b = 0; b <= lb; ++b) {
        for (int d = 0; d <= ld; ++d) {
          int v = cur[id(a, b, d)];
          if (!v) continue;

          for (int t = 0; t <= 1; ++t) {
            int ta = min(a + (t != s[i] - '0'), k + 1);
            int tb = min(b + (t != asc[i] - '0'), k);
            int td = min(d + (t != desc[i] - '0'), k);

            int& to = nxt[id(ta, tb, td)];
            to += v;
            if (to >= MOD) to -= MOD;
          }
        }
      }
    }

    swap(cur, nxt);
  }

  int ans = 0;
  for (int a = 0; a < X; ++a) {
    for (int b = 0; b < Y; ++b) {
      for (int d = 0; d < Z; ++d) {
        if (a <= k || b <= k - 1 || d <= k - 1)
          ans = (ans + cur[id(a, b, d)]) % MOD;
      }
    }
  }

  cout << ans;
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(NULL);
  cout.tie(NULL);

  solve();
  return 0;
}

/*
k = 0 -> chi co s
k >= 1 -> B(s, k) U B(asc, k - 1) U B(desc, k - 1)
  (B(u, r) = cac chuoi co khoang cach Hamming toi u <= r)

dp[a][b][d] = so cach chon t sao cho
  a = d(t, s), b = d(t, asc), d = d(t, desc) (da bi chan tren)
dem cac trang thai a <= k hoac b <= k - 1 hoac d <= k - 1
*/
