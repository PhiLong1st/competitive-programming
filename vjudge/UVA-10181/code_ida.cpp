#include <bits/stdc++.h>
#define int long long
#define TASK "A"
using namespace std;

const int INF = 1e9;

int a[5][5];
int pos[17][2];
int dist[5][5][17];

string cmd = "LUDR";
int dr[4] = {0, -1, 1, 0};
int dc[4] = {-1, 0, 0, 1};

int limitCost;
bool isSolved;
string steps;

void init() {
  int cnt = 0;

  for (int r = 1; r <= 4; ++r) {
    for (int c = 1; c <= 4; ++c) {
      ++cnt;
      pos[cnt][0] = r;
      pos[cnt][1] = c;
    }
  }

  for (int r = 1; r <= 4; ++r) {
    for (int c = 1; c <= 4; ++c) {
      for (int v = 1; v <= 15; ++v)
        dist[r][c][v] = abs(r - pos[v][0]) + abs(c - pos[v][1]);
    }
  }
}

bool canSolve() {
  int inv = 0, row = 0;
  vector<int> v;

  for (int r = 1; r <= 4; ++r) {
    for (int c = 1; c <= 4; ++c) {
      if (a[r][c] == 0)
        row = r;
      else
        v.push_back(a[r][c]);
    }
  }

  for (int i = 0; i < 15; ++i) {
    for (int j = i + 1; j < 15; ++j) inv += v[i] > v[j];
  }

  return (inv + row) % 2 == 0;
}

int getH() {
  int total = 0;

  for (int r = 1; r <= 4; ++r) {
    for (int c = 1; c <= 4; ++c) total += dist[r][c][a[r][c]];
  }

  return total;
}

int ida(int r, int c, int cost, int h, int preK) {
  if (h == 0) {
    isSolved = true;
    return cost;
  }

  int f = cost + h;
  if (f > limitCost) return f;

  int nxtLimit = INF;

  for (int k = 0; k < 4; ++k) {
    bool isOppsiteDir = k + preK == 3;
    if (isOppsiteDir) continue;

    int nR = r + dr[k];
    int nC = c + dc[k];

    bool isInGrid = 1 <= nR && nR <= 4 && 1 <= nC && nC <= 4;
    if (!isInGrid) continue;

    int cellVal = a[nR][nC];
    int nxtH = h - dist[nR][nC][cellVal] + dist[r][c][cellVal];

    swap(a[r][c], a[nR][nC]);
    steps.push_back(cmd[k]);

    int val = ida(nR, nC, cost + 1, nxtH, k);
    if (isSolved) return val;

    steps.pop_back();
    swap(a[r][c], a[nR][nC]);

    nxtLimit = min(nxtLimit, val);
  }

  return nxtLimit;
}

void solve() {
  if (!canSolve()) {
    cout << "This puzzle is not solvable.\n";
    return;
  }

  int r = 0, c = 0;
  for (int i = 1; i <= 4; ++i) {
    for (int j = 1; j <= 4; ++j) {
      if (a[i][j] == 0) r = i, c = j;
    }
  }

  int h = getH();
  limitCost = h;
  isSolved = false;
  steps.clear();

  while (!isSolved) limitCost = ida(r, c, 0, h, -1);

  cout << steps << '\n';
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".input", "r")) {
    freopen(TASK ".input", "r", stdin);
    freopen(TASK ".output", "w", stdout);
  }

  init();

  int numTest;
  cin >> numTest;

  while (numTest--) {
    for (int r = 1; r <= 4; ++r) {
      for (int c = 1; c <= 4; ++c) cin >> a[r][c];
    }

    solve();
  }
}
