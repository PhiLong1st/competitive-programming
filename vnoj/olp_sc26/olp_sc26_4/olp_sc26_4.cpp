#include <bits/stdc++.h>
#define pii pair<int, int>
#define int long long
#define TASK "A"
using namespace std;

int h, w, n;
vector<vector<int>> grid;
vector<int> colIdx;

namespace SUB1 {
struct State {
  int cur;
  vector<vector<int>> grid;
  vector<pii> res;

  void normalize() {
    bool isOk = true;

    while (isOk && cur <= n) {
      isOk = false;

      for (int c = 1; c <= w; ++c) {
        if (!grid[c].empty() && grid[c].back() == cur) {
          grid[c].pop_back();
          ++cur;

          isOk = true;
          break;
        }
      }
    }
  }
};

struct Node {
  vector<vector<int>> grid;
  int cur, g, parent;
  pair<int, int> mv;
};

void solve() {
  vector<vector<int>> initGrid = grid;
  vector<vector<pii>> resList;
  vector<pii> resWay1;

  auto getBestCol = [&](int execptCol) -> int {
    for (int c = 1; c <= w; ++c) {
      if ((int)grid[c].size() >= h || c == execptCol) continue;
      if ((int)grid[c].size() == 0) return c;
    }

    int maxx = -1;
    vector<int> cols;

    for (int c = 1; c <= w; ++c) {
      if ((int)grid[c].size() >= h || c == execptCol) continue;

      if (maxx < h - (int)grid[c].size()) {
        maxx = h - (int)grid[c].size();
        cols.clear();
        cols.push_back(c);
      } else if (maxx == h - (int)grid[c].size()) {
        cols.push_back(c);
      }
    }

    if (cols.empty()) return -1;
    return cols[rand() % (int)cols.size()];
  };

  auto printBestRes = [&](vector<vector<pair<int, int>>>& res) -> void {
    int minResSize = INT_MAX;
    int resIdx = -1;

    for (int i = 0; i < res.size(); ++i) {
      if (minResSize <= (int)res[i].size()) continue;

      minResSize = (int)res[i].size();
      resIdx = i;
    }

    cout << (int)res[resIdx].size() << '\n';
    for (auto r : res[resIdx]) cout << r.first << ' ' << r.second << '\n';
  };

  for (int turn = 1; turn <= n; ++turn) {
    while (grid[colIdx[turn]].back() != turn) {
      int from = colIdx[turn];
      int bestCol = getBestCol(from);

      int val = grid[from].back();
      grid[from].pop_back();

      grid[bestCol].push_back(val);
      colIdx[val] = bestCol;

      resWay1.push_back({val, bestCol});
    }

    grid[colIdx[turn]].pop_back();
  }

  resList.push_back(resWay1);

  auto lowerBound = [&](const vector<vector<int>>& g) -> int {
    int cnt = 0;
    for (int c = 1; c <= w; ++c) {
      int mn = INT_MAX;
      for (int x : g[c]) {
        if (x > mn) ++cnt;
        mn = min(mn, x);
      }
    }
    return cnt;
  };

  auto keyOf = [&](const vector<vector<int>>& g) -> string {
    vector<string> cs;
    for (int c = 1; c <= w; ++c) {
      string t;
      for (int x : g[c]) t += (char)x;
      cs.push_back(t);
    }
    sort(cs.begin(), cs.end());
    string k;
    for (auto& t : cs) k += t, k += (char)0;
    return k;
  };

  State startState;
  startState.cur = 1;
  startState.grid = initGrid;
  startState.normalize();

  vector<Node> pool;
  unordered_map<string, int> bestG;

  priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>>
      pq;

  int ub = (int)resWay1.size();
  int startLb = lowerBound(startState.grid);

  if (startLb < ub) {
    pool.push_back({startState.grid, startState.cur, 0, -1, {0, 0}});
    bestG[keyOf(startState.grid)] = 0;
    pq.push({startLb, 0, 0});
  }

  while (!pq.empty()) {
    auto [f, ng, id] = pq.top();
    pq.pop();

    Node node = pool[id];
    if (ng > bestG[keyOf(node.grid)]) continue;

    if (node.cur > n) {
      vector<pair<int, int>> path;
      for (int i = id; pool[i].parent != -1; i = pool[i].parent)
        path.push_back(pool[i].mv);
      reverse(path.begin(), path.end());
      resList.push_back(path);
      break;
    }

    for (int from = 1; from <= w; ++from) {
      if (node.grid[from].empty()) continue;

      for (int to = 1; to <= w; ++to) {
        if (to == from || (int)node.grid[to].size() >= h) continue;

        State nextState;
        nextState.cur = node.cur;
        nextState.grid = node.grid;

        int val = nextState.grid[from].back();
        nextState.grid[from].pop_back();
        nextState.grid[to].push_back(val);
        nextState.normalize();

        int g = node.g + 1;
        int nf = g + lowerBound(nextState.grid);
        if (nf >= ub) continue;

        string k = keyOf(nextState.grid);
        auto it = bestG.find(k);
        if (it != bestG.end() && it->second <= g) continue;
        bestG[k] = g;

        pool.push_back({nextState.grid, nextState.cur, g, id, {val, to}});
        pq.push({nf, g, (int)pool.size() - 1});
      }
    }
  }

  printBestRes(resList);
}
};  // namespace SUB1

namespace SUB2 {
void solve() {}
};  // namespace SUB2

int32_t main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  cin >> h >> w >> n;

  grid.assign(w + 1, vector<int>());
  colIdx.assign(n + 1, 0);

  vector<vector<int>> rows(h + 1, vector<int>(w + 1));
  for (int i = 1; i <= h; ++i)
    for (int j = 1; j <= w; ++j) cin >> rows[i][j];

  for (int i = h; i >= 1; --i) {
    for (int j = 1; j <= w; ++j) {
      int x = rows[i][j];
      if (x == 0) continue;

      grid[j].push_back(x);
      colIdx[x] = j;
    }
  }

  bool isSub1 = w <= 5 && n <= 10;

  if (isSub1) {
    SUB1::solve();
    return 0;
  }

  SUB2::solve();
  return 0;
}