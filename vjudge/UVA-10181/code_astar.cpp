#include <bits/stdc++.h>
#define int long long
#define TASK "A"
using namespace std;

int a[5][5];
const int LIMIT_STEPS = 50;

struct State {
  int cost;
  int h;
  char grid[5][5];

  State() {
    cost = 0;
    h = 0;

    for (int r = 0; r <= 4; ++r) {
      for (int c = 0; c <= 4; ++c) grid[r][c] = 0;
    }
  }

  int getH() {
    int total = 0;

    for (int r = 1; r <= 4; ++r) {
      for (int c = 1; c <= 4; ++c) {
        int v = grid[r][c];
        if (v == 0) continue;
        total += abs((v - 1) / 4 + 1 - r) + abs((v - 1) % 4 + 1 - c);
      }
    }

    return total;
  }

  int getHash() {
    int hashId = 0;

    for (int r = 1; r <= 4; ++r) {
      for (int c = 1; c <= 4; ++c) hashId = hashId * 16 + grid[r][c];
    }

    return hashId;
  }

  bool isGoal() {
    int cnt = 1;

    for (int r = 1; r <= 4; ++r) {
      for (int c = 1; c <= 4; ++c) {
        if (grid[r][c] != cnt++ % 16) return false;
      }
    }

    return true;
  }

  bool operator<(const State& other) const {
    int f = cost + h;
    int otherF = other.cost + other.h;
    if (f != otherF) return f > otherF;
    return cost < other.cost;
  }
};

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

void solve() {
  if (!canSolve()) {
    cout << "This puzzle is not solvable.\n";
    return;
  }

  string cmd = "LRUD";
  int dr[4] = {0, 0, -1, 1};
  int dc[4] = {-1, 1, 0, 0};

  State firstState;
  for (int r = 1; r <= 4; ++r) {
    for (int c = 1; c <= 4; ++c) firstState.grid[r][c] = a[r][c];
  }
  firstState.h = firstState.getH();

  priority_queue<State> que;
  que.push(firstState);

  unordered_map<int, pair<char, char>> best;
  best[firstState.getHash()] = {0, -1};

  while (!que.empty()) {
    State curState = que.top();
    que.pop();

    if (curState.cost > best[curState.getHash()].first) continue;

    int r = 0, c = 0;
    for (int i = 1; i <= 4; ++i) {
      for (int j = 1; j <= 4; ++j) {
        if (curState.grid[i][j] == 0) r = i, c = j;
      }
    }

    if (curState.isGoal()) {
      string steps;

      while (true) {
        int k = best[curState.getHash()].second;
        if (k == -1) break;

        steps.push_back(cmd[k]);
        int pR = r - dr[k];
        int pC = c - dc[k];
        swap(curState.grid[r][c], curState.grid[pR][pC]);
        r = pR, c = pC;
      }

      reverse(steps.begin(), steps.end());
      cout << steps << '\n';
      return;
    }

    for (int k = 0; k < 4; ++k) {
      int nR = r + dr[k];
      int nC = c + dc[k];

      bool isInGrid = 1 <= nR && nR <= 4 && 1 <= nC && nC <= 4;
      if (!isInGrid) continue;

      State nxtState = curState;
      swap(nxtState.grid[r][c], nxtState.grid[nR][nC]);

      nxtState.cost++;
      nxtState.h = nxtState.getH();

      if (nxtState.cost + nxtState.h > LIMIT_STEPS) continue;

      int hashId = nxtState.getHash();
      auto it = best.find(hashId);
      if (it != best.end() && it->second.first <= nxtState.cost) continue;

      best[hashId] = {nxtState.cost, k};
      que.push(nxtState);
    }
  }

  cout << "This puzzle is not solvable.\n";
}

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".input", "r")) {
    freopen(TASK ".input", "r", stdin);
    freopen(TASK ".output", "w", stdout);
  }

  int numTest;
  cin >> numTest;

  while (numTest--) {
    for (int r = 1; r <= 4; ++r) {
      for (int c = 1; c <= 4; ++c) cin >> a[r][c];
    }

    solve();
  }
}
