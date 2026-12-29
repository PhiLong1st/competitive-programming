#include <bits/stdc++.h>
#define pii pair<int, int>
#define int long long
#define TASK "A"
using namespace std;

int h, w, n;
vector<vector<int>> grid;
vector<vector<int>> rows(h + 1, vector<int>(w + 1));

namespace SUB1 {
vector<int> colIdx;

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

  colIdx.assign(n + 1, 0);

  for (int i = h; i >= 1; --i) {
    for (int j = 1; j <= w; ++j) {
      int x = rows[i][j];
      if (x == 0) continue;

      colIdx[x] = j;
    }
  }

  auto getMinOfCol = [&](int col) -> int {
    int minVal = n + 1;
    for (int x : grid[col]) minVal = min(minVal, x);
    return minVal;
  };

  auto getBestCol = [&](int fromCol) -> int {
    int bestCol = -1;
    int valTop = grid[fromCol].back();

    for (int col = 1; col <= w; ++col) {
      if (col == fromCol || (int)grid[col].size() >= h) continue;

      if (bestCol == -1) {
        bestCol = col;
        continue;
      }

      int minCol = getMinOfCol(col);
      int bestMin = getMinOfCol(bestCol);

      bool isOk = bestMin < valTop ? minCol > bestMin
                                   : (valTop < minCol && minCol < bestMin);

      if (isOk) bestCol = col;
    }

    return bestCol;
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
        if (it != bestG.end() && (*it).second <= g) continue;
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
const int MAX_SIZE = 13;
const int MAX_N = 150;
const int START_WIDTH = 30;
const double TIME_LIMIT = 0.9;

int zobrist[MAX_N][MAX_SIZE];
int mul;

struct State {
  int val[MAX_SIZE][MAX_SIZE], minOfCol[MAX_SIZE][MAX_SIZE];
  int colSz[MAX_SIZE], colIdx[MAX_N];
  int colHash[MAX_SIZE];
  int cur, badCnt, last, id;

  int getTopCol(int col) { return val[col][colSz[col]]; }

  int getMinOfCol(int col) { return minOfCol[col][colSz[col]]; }

  int getKey() {
    int k = 0;
    for (int c = 1; c <= w; ++c) {
      int x = colHash[c];
      x = (x ^ (x >> 31)) * mul;
      k += x ^ (x >> 29);
    }
    return k;
  }

  void push(int x, int col) {
    int curMin = getMinOfCol(col);
    int idx = ++colSz[col];

    minOfCol[col][idx] = min(curMin, x);
    val[col][idx] = x;
    colIdx[x] = col;

    colHash[col] ^= zobrist[x][idx];
    badCnt += curMin < x;
  }

  int pop(int c) {
    int x = getTopCol(c);

    badCnt -= getMinOfCol(c) < getTopCol(c);
    colHash[c] ^= zobrist[x][colSz[c]];

    --colSz[c];

    return x;
  }

  void normalize() {
    while (cur <= n && getTopCol(colIdx[cur]) == cur) {
      pop(colIdx[cur]);
      ++cur;
      last = 0;
    }
  }

  void moveToCol(int fromCol, int toCol) {
    int val = pop(fromCol);
    push(val, toCol);

    last = toCol;
    normalize();
  }
};

struct Node {
  int par;
  pii step;
};

struct Candidate {
  double score;
  int idx, from, to;

  bool operator<(const Candidate& o) const { return score < o.score; }
};

void prepare() {
  mt19937_64 rng(307);
  for (auto& row : zobrist)
    for (auto& x : row) x = rng();

  mul = rng() | 1;
}

void solve() {
  prepare();

  auto startTime = chrono::steady_clock::now();
  vector<pii> bestRes;

  auto elapsed = [&]() -> double {
    chrono::duration<double> d = chrono::steady_clock::now() - startTime;
    return d.count();
  };

  auto getBestCol = [&](State& s, int fromCol) -> int {
    int bestCol = -1;
    int valTop = s.getTopCol(fromCol);

    for (int col = 1; col <= w; ++col) {
      if (col == fromCol || s.colSz[col] >= h) continue;

      if (bestCol == -1) {
        bestCol = col;
        continue;
      }

      int minCol = s.getMinOfCol(col);
      int bestMin = s.getMinOfCol(bestCol);

      bool isOk = bestMin < valTop ? minCol > bestMin
                                   : (valTop < minCol && minCol < bestMin);

      if (isOk) bestCol = col;
    }

    return bestCol;
  };

  auto tryGreedy = [&](State state, vector<pii>* path) -> int {
    int greedyRes = 0;

    while (state.cur <= n) {
      int fromCol = state.colIdx[state.cur];
      int toCol = getBestCol(state, fromCol);

      if (path) (*path).push_back({state.getTopCol(fromCol), toCol});
      state.moveToCol(fromCol, toCol);
      ++greedyRes;
    }

    return greedyRes;
  };

  auto getScore = [&](State& s, int greedyCnt) -> double {
    double score = s.badCnt + 0.3 * (greedyCnt - s.badCnt);

    for (int c = 1; c <= w; ++c)
      score += (double)(n + 1 - s.getMinOfCol(c)) / (n + 2 - s.cur);

    return score;
  };

  auto canMove = [&](State& s, int from, int to) -> bool {
    if (to == from || s.colSz[to] >= h) return false;
    if (s.colSz[from] == 1 && s.colSz[to] == 0) return false;
    return from == s.colIdx[s.cur] || s.getMinOfCol(to) > s.getTopCol(from);
  };

  auto beamSearch = [&](State& startState, int width) -> bool {
    bool isCut = false;
    vector<Node> pool = {{-1, {0, 0}}};
    vector<State> beam = {startState}, nextBeam;
    vector<Candidate> cands;
    unordered_set<int> seen;

    auto updateBestRes = [&](State& s, int parent, pii mv) -> void {
      bestRes = {mv};

      for (int i = parent; pool[i].par != -1; i = pool[i].par)
        bestRes.push_back(pool[i].step);

      reverse(bestRes.begin(), bestRes.end());
      tryGreedy(s, &bestRes);
    };

    for (int g = 1; !beam.empty(); ++g) {
      cands.clear();
      seen.clear();

      for (int i = 0; i < (int)beam.size(); ++i) {
        State& beamState = beam[i];
        if (i % 16 == 0 && elapsed() > TIME_LIMIT) return false;

        for (int from = 1; from <= w; ++from) {
          if (beamState.colSz[from] == 0 || from == beamState.last) continue;

          bool usedEmpty = false;

          for (int to = 1; to <= w; ++to) {
            if (!canMove(beamState, from, to)) continue;
            if (beamState.colSz[to] == 0) {
              if (usedEmpty) continue;
              usedEmpty = true;
            }

            State nextState = beamState;
            nextState.moveToCol(from, to);

            if (g + nextState.badCnt >= (int)bestRes.size()) continue;

            if (!seen.insert(nextState.getKey()).second) continue;

            int greedyRes = tryGreedy(nextState, nullptr);

            if (g + greedyRes < (int)bestRes.size())
              updateBestRes(nextState, beamState.id,
                            {beamState.getTopCol(from), to});

            cands.push_back({getScore(nextState, greedyRes), i, from, to});
          }
        }
      }

      if ((int)cands.size() > width) {
        isCut = true;
        nth_element(cands.begin(), cands.begin() + width, cands.end());
        cands.resize(width);
      }

      nextBeam.clear();

      for (auto& cand : cands) {
        State s = beam[cand.idx];
        pool.push_back({s.id, {s.getTopCol(cand.from), cand.to}});

        s.moveToCol(cand.from, cand.to);
        s.id = (int)pool.size() - 1;

        nextBeam.push_back(s);
      }

      swap(beam, nextBeam);
    }

    return isCut;
  };

  State startState;

  memset(&startState, 0, sizeof(startState));
  startState.cur = 1;

  for (int c = 1; c <= w; ++c) {
    startState.minOfCol[c][0] = n + 1;
    for (int x : grid[c]) startState.push(x, c);
  }

  startState.normalize();
  tryGreedy(startState, &bestRes);

  int width = START_WIDTH;
  while ((int)bestRes.size() > startState.badCnt) {
    double lastTime = elapsed();
    if (!beamSearch(startState, width)) break;

    double ratio = (TIME_LIMIT - elapsed()) / (elapsed() - lastTime);
    if (ratio < 0.3) break;
    width *= max(1.3, min(3.0, 0.9 * ratio));
  }

  cout << (int)bestRes.size() << '\n';
  for (auto r : bestRes) cout << r.first << ' ' << r.second << '\n';
}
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
  rows.assign(h + 1, vector<int>(w + 1, 0));

  for (int i = 1; i <= h; ++i)
    for (int j = 1; j <= w; ++j) cin >> rows[i][j];

  for (int i = h; i >= 1; --i) {
    for (int j = 1; j <= w; ++j) {
      int x = rows[i][j];
      if (x == 0) continue;

      grid[j].push_back(x);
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