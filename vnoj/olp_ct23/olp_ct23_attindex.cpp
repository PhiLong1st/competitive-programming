#include <bits/stdc++.h>
using namespace std;

#define int long long
#define TASK "A"
// g++ -O2  A.cpp -o A && ./A

string s;
int p, q, n;
vector<pair<int, int>> queries;

namespace SUB1 {

void solve() {
  for (int i = 1; i <= q; ++i) {
    auto [l, r] = queries[i];

    int res = 0;

    for (int x = l; x <= r; ++x) {
      for (int y = x; y <= r; ++y) {
        int rem = 0;
        for (int j = x; j <= y; ++j) rem = (rem * 10 + (s[j] - '0')) % p;
        res += (rem == 0);
      }
    }

    cout << res << '\n';
  }
}
};  // namespace SUB1

namespace SUB2 {
vector<int> pf, pfTotal;
void solve() {
  pf.assign(n + 1, 0);
  pfTotal.assign(n + 1, 0);

  for (int i = 1; i <= n; ++i) {
    pf[i] = pf[i - 1];
    pfTotal[i] = pfTotal[i - 1];

    if ((s[i] - '0') % p) continue;
    pf[i]++;
    pfTotal[i] += i;
  }

  for (int i = 1; i <= q; ++i) {
    auto [l, r] = queries[i];
    int cnt = pf[r] - pf[l - 1];
    int total = pfTotal[r] - pfTotal[l - 1];
    cout << total - cnt * (l - 1) << '\n';
  }
}
};  // namespace SUB2

namespace SUB3 {
void solve() {}
};  // namespace SUB3

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  cin >> p >> s;
  s = " " + s;

  n = s.size();

  cin >> q;
  queries.assign(q + 1, {0, 0});

  for (int i = 1; i <= q; ++i) cin >> queries[i].first >> queries[i].second;

  if (max(n, q) <= 101) {
    SUB1::solve();
    return 0;
  }

  if (p == 2) {
    SUB2::solve();
    return 0;
  }

  SUB3::solve();

  return 0;
}

//