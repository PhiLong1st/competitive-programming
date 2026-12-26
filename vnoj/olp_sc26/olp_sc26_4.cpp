#include <bits/stdc++.h>
#define int long long
#define TASK "A"
using namespace std;

int h, w, n;

struct State {
  int cur;
  vector<vector<int>> grid;
  vector<pair<int, int>> res;

  void normalize() {
    bool ok = true;
    while (ok && cur <= n) {
      ok = false;
      for (int c = 1; c <= w; ++c) {
        if (!grid[c].empty() && grid[c].back() == cur) {
          grid[c].pop_back();
          ++cur;
          ok = true;
          break;
        }
      }
    }
  }
};

int32_t main() {
  ios_base::sync_with_stdio(false);
  cin.tie(0), cout.tie(0);

  if (fopen(TASK ".inp", "r")) {
    freopen(TASK ".inp", "r", stdin);
    freopen(TASK ".out", "w", stdout);
  }

  cin >> h >> w >> n;

  vector<vector<int>> grid(w + 1);
  vector<int> colIdx(n + 1);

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

  vector<vector<int>> initGrid = grid;

  vector<vector<pair<int, int>>> resList;
  vector<pair<int, int>> resWay1;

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

  bool greedyOk = true;

  for (int turn = 1; turn <= n && greedyOk; ++turn) {
    while (grid[colIdx[turn]].back() != turn) {
      int from = colIdx[turn];
      int bestCol = getBestCol(from);

      if (bestCol == -1) {
        greedyOk = false;
        break;
      }

      int val = grid[from].back();
      grid[from].pop_back();

      grid[bestCol].push_back(val);
      colIdx[val] = bestCol;

      resWay1.push_back({val, bestCol});
    }

    if (greedyOk) grid[colIdx[turn]].pop_back();
  }

  if (greedyOk) resList.push_back(resWay1);

  bool isSub1 = w <= 5 && n <= 10;

  int ub = greedyOk ? (int)resWay1.size() : INT_MAX;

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

  if (isSub1) {
    struct Node {
      vector<vector<int>> grid;
      int cur, g, parent;
      pair<int, int> mv;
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

    State start;
    start.cur = 1;
    start.grid = initGrid;
    start.normalize();

    vector<Node> pool;
    unordered_map<string, int> bestG;

    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>,
                   greater<tuple<int, int, int>>>
        pq;

    int startLb = lowerBound(start.grid);
    if (startLb < ub) {
      pool.push_back({start.grid, start.cur, 0, -1, {0, 0}});
      bestG[keyOf(start.grid)] = 0;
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

          State nxt;
          nxt.cur = node.cur;
          nxt.grid = node.grid;
          int val = nxt.grid[from].back();
          nxt.grid[from].pop_back();
          nxt.grid[to].push_back(val);
          nxt.normalize();

          int g = node.g + 1;
          int nf = g + lowerBound(nxt.grid);
          if (nf >= ub) continue;

          string k = keyOf(nxt.grid);
          auto it = bestG.find(k);
          if (it != bestG.end() && it->second <= g) continue;
          bestG[k] = g;

          pool.push_back({nxt.grid, nxt.cur, g, id, {val, to}});
          pq.push({nf, g, (int)pool.size() - 1});
        }
      }
    }
  }

  printBestRes(resList);
}