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
  bool dfs(int a) { // dist[a] = 0: entered this phase
    int t = exchange(dist[a], 0) + 1;
    for (int b : g[a])
      if (mr[b] < 0 || (dist[mr[b]] == t && dfs(mr[b])))
        return ml[a] = b, mr[b] = a, true;
    return false;
  }
  int run() {
    for (int res = 0;;) {
      dist.assign(n, 0);
      vi q;
      bool f = 0;
      rep(a, 0, n)
        if (ml[a] < 0) q.push_back(a), dist[a] = 1;
      rep(i, 0, sz(q)) for (int b : g[q[i]]) {
        int c = mr[b];
        if (c < 0) f = 1;
        else if (!dist[c])
          dist[c] = dist[q[i]] + 1, q.push_back(c);
      }
      if (!f) return res;
      rep(a, 0, n) if (ml[a] < 0) res += dfs(a);
    }
  }
};
// --- uses ---
// After run(): (left, right) parts of a min vertex cover.
// The last bfs marked (dist > 0) the left vertices that
// alternating paths reach from free ones; cover = the
// unmarked left ones and the right neighbours of marked.
pair<vi, vi> vertexCover(HK& h) {
  vi L, R, vr(h.m);
  rep(a, 0, h.n) if (!h.dist[a]) L.push_back(a);
  else for (int b : h.g[a]) vr[b] = 1;
  rep(b, 0, h.m) if (vr[b]) R.push_back(b);
  return {L, R};
}
