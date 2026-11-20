/**
 * Name: Hopcroft-Karp
 * Description: Maximum bipartite matching; `ml[a]` / `mr[b]` is
 *   the partner or $-1$. The minimum vertex cover's complement
 *   is a maximum independent set.
 * Time: $O(E sqrt(V))$
 */
#pragma once
struct HK {
  int n, m;
  vector<vi> g;
  vi ml, mr, dist;
  HK(int n, int m)
      : n(n), m(m), g(n), ml(n, -1), mr(m, -1) {}
  void addEdge(int a, int b) { g[a].push_back(b); }
  bool bfs() {
    dist.assign(n, -1);
    queue<int> q;
    rep(a, 0, n) if (ml[a] < 0) dist[a] = 0, q.push(a);
    bool found = false;
    while (sz(q)) {
      int a = q.front();
      q.pop();
      for (int b : g[a]) {
        int c = mr[b];
        if (c < 0) found = true;
        else if (dist[c] < 0)
          dist[c] = dist[a] + 1, q.push(c);
      }
    }
    return found;
  }
  bool dfs(int a) {
    for (int b : g[a]) {
      int c = mr[b];
      if (c < 0 || (dist[c] == dist[a] + 1 && dfs(c)))
        return ml[a] = b, mr[b] = a, true;
    }
    dist[a] = -1;
    return false;
  }
  int run() {
    int res = 0;
    while (bfs())
      rep(a, 0, n) if (ml[a] < 0 && dfs(a)) ++res;
    return res;
  }
};
// --- uses ---
// After run(): (left, right) parts of a min vertex cover.
// The last bfs marked (dist >= 0) the left vertices that
// alternating paths reach from free ones; cover = the
// unmarked left ones and the right neighbours of marked.
pair<vi, vi> vertexCover(HK& h) {
  vi L, R, vr(h.m);
  rep(a, 0, h.n) if (h.dist[a] < 0) L.push_back(a);
  else for (int b : h.g[a]) vr[b] = 1;
  rep(b, 0, h.m) if (vr[b]) R.push_back(b);
  return {L, R};
}
