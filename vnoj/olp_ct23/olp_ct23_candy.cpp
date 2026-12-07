#include <bits/stdc++.h>
using namespace std;

#define int long long
#define TASK "A"
// g++ -O2  A.cpp -o A && ./A

const int maxN = 2e5 + 0307;

int n, q;
int a[maxN];
bool isOk[10][maxN];

struct Query {
  int t;
  vector<int> input;
} queries[maxN];

namespace SUB1 {
void solve() {
  for (int i = 0; i < q; ++i) {
    if (queries[i].t == 1) {
      a[queries[i].input[0]] = queries[i].input[1];
    } else {
      int l = queries[i].input[0];
      int r = queries[i].input[1];
      int k = queries[i].input[2];

      int sum = 0;
      int bonus = 0;
      for (int j = l; j <= r; ++j) {
        if (isOk[k][j]) bonus += a[j];
        sum += a[j];
      }

      cout << sum + bonus << '\n';
    }
  }
}
}  // namespace SUB1

namespace SUB4 {
int bit[10][maxN];

void update(int k, int pos, int delta) {
  for (; pos <= n; pos += pos & -pos) bit[k][pos] += delta;
}

int getSum(int k, int pos) {
  int res = 0;
  for (; pos > 0; pos -= pos & -pos) res += bit[k][pos];
  return res;
}

int weight(int k, int pos, int val) { return isOk[k][pos] ? 2 * val : val; }

void solve() {
  for (int i = 1; i <= n; ++i) {
    for (int k = 1; k <= 9; ++k) update(k, i, weight(k, i, a[i]));
  }

  for (int i = 0; i < q; ++i) {
    if (queries[i].t == 1) {
      int pos = queries[i].input[0];
      int val = queries[i].input[1];

      for (int k = 1; k <= 9; ++k) {
        update(k, pos, weight(k, pos, val) - weight(k, pos, a[pos]));
      }
      a[pos] = val;
    } else {
      int l = queries[i].input[0];
      int r = queries[i].input[1];
      int k = queries[i].input[2];

      cout << getSum(k, r) - getSum(k, l - 1) << '\n';
    }
  }
}
}  // namespace SUB4

void prepare() {
  for (int i = 1; i <= n; ++i) {
    for (int j = 1; j <= 9; ++j) isOk[j][i] |= (i % j == 0);

    int temp = i;
    while (temp > 0) {
      int d = temp % 10;
      isOk[d][i] = 1;
      temp /= 10;
    }
  }
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  cin >> n >> q;
  for (int i = 1; i <= n; ++i) cin >> a[i];

  for (int i = 0; i < q; ++i) {
    int t;
    cin >> t;

    queries[i].t = t;

    if (t == 1) {
      int pos, val;
      cin >> pos >> val;

      queries[i].input.push_back(pos);
      queries[i].input.push_back(val);
    } else {
      int l, r, k;
      cin >> l >> r >> k;

      queries[i].input.push_back(l);
      queries[i].input.push_back(r);
      queries[i].input.push_back(k);
    }
  }

  prepare();

  if (max(n, q) <= 200) {
    SUB1 ::solve();
    return 0;
  }

  SUB4 ::solve();

  return 0;
}