#include <bits/stdc++.h>
#define int long long
#define TASK "A"

using namespace std;

const int MAXN = 2e5 + 0307;

int n;
int a[MAXN];

namespace SUB12 {
vector<set<int>> save;

int gcd(int a, int b) {
  if (a < b) swap(a, b);
  return b == 0 ? a : gcd(b, a % b);
}

bool check() { return n <= 300; }

void solve() {
  save.assign(n + 2, set<int>());
  for (int i = 1; i <= n; ++i) save[i].insert(a[i]);

  int ans = n;
  vector<int> tmp;

  for (int sz = 2; sz <= n; ++sz) {
    for (int i = 1; i + sz - 1 <= n; ++i) {
      int r = i + sz - 1;

      tmp.clear();
      tmp.push_back(a[r]);
      for (int c : save[i]) tmp.push_back(gcd(c, a[r]));
      for (int x : tmp) save[i].insert(x);

      ans += (int)save[i].size();
    }
  }

  cout << ans << '\n';
}
};  // namespace SUB12

namespace SUB3 {
bool check() { return n <= 2000; }
void solve() {}
};  // namespace SUB3

namespace SUB4 {
map<int, int> last;

bool check() {
  for (int i = 1; i <= n; ++i)
    if (a[i] <= 0 || (a[i] & (a[i] - 1)) != 0) return false;
  return true;
}

void solve() {
  int ans = 0;
  for (int i = 1; i <= n; ++i) {
    ans += (i - last[a[i]]) * (n - i + 1);
    last[a[i]] = i;
  }

  cout << ans << '\n';
}
};  // namespace SUB4

namespace SUB5 {
bool check() {
  int maxx = *max_element(a + 1, a + n + 1);
  return maxx <= 100;
}

void solve() {}
};  // namespace SUB5

namespace SUB6 {
void solve() {}
};  // namespace SUB6

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0);
  cout.tie(0);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  cin >> n;
  for (int i = 1; i <= n; ++i) cin >> a[i];

  if (SUB12::check()) {
    SUB12::solve();
    return 0;
  }

  if (SUB3::check()) {
    SUB3::solve();
    return 0;
  }

  if (SUB4::check()) {
    SUB4::solve();
    return 0;
  }

  if (SUB5::check()) {
    SUB5::solve();
    return 0;
  }

  SUB6::solve();

  return 0;
}