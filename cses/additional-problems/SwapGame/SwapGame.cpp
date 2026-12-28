#include <bits/stdc++.h>
#define int long long
#define TASK "A"
using namespace std;

int a[4][4];
// g++ -O2 SwapGame.cpp -o  A && ./A

struct State {
  int cost;
  int grid[4][4];

  State() {
    cost = 0;

    for (int i = 1; i <= 3; ++i) {
      for (int j = 1; j <= 3; ++j) grid[i][j] = 0;
    }
  }

  int getHash() {
    int hashId = 0;
    for (int i = 1; i <= 3; ++i) {
      for (int j = 1; j <= 3; ++j) hashId = hashId * 10 + grid[i][j];
    }

    return hashId;
  }
};

int32_t main() {
  ios_base::sync_with_stdio(0);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".input", "r")) {
    freopen(TASK ".input", "r", stdin);
    freopen(TASK ".output", "w", stdout);
  }

  for (int i = 1; i <= 3; ++i) {
    for (int j = 1; j <= 3; ++j) {
      cin >> a[i][j];
    }
  }

  queue<State> que;
  unordered_set<int> vst;
  vst.reserve(400000);

  int dx[4] = {0, 0, 1, -1};
  int dy[4] = {-1, 1, 0, 0};

  State firstState;
  firstState.cost = 0;
  for (int i = 1; i <= 3; ++i) {
    for (int j = 1; j <= 3; ++j) {
      firstState.grid[i][j] = a[i][j];
    }
  }

  que.push(firstState);
  vst.insert(firstState.getHash());

  while (!que.empty()) {
    State curState = que.front();
    que.pop();

    bool isOk = true;
    for (int r = 1; r <= 3; ++r) {
      for (int c = 1; c <= 3; ++c) {
        if (curState.grid[r][c] == (r - 1) * 3 + c) continue;

        isOk = false;
        for (int k = 0; k < 4; ++k) {
          int nR = r + dx[k];
          int nC = c + dy[k];

          bool isInGrid = 1 <= nR && nR <= 3 && 1 <= nC && nC <= 3;
          if (!isInGrid) continue;

          swap(curState.grid[r][c], curState.grid[nR][nC]);

          if (vst.insert(curState.getHash()).second) {
            que.push(curState);
            que.back().cost++;
          }

          swap(curState.grid[r][c], curState.grid[nR][nC]);
        }
      }
    }

    if (isOk) {
      cout << curState.cost << '\n';
      return 0;
    }
  }
}