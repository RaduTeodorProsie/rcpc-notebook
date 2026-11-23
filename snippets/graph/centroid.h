/**
 * Name: Centroid decomposition
 * Description: `go(solve)` calls `solve(c)` for every centroid, top-down.
 *   Inside, vertices with `removed` set belong to earlier levels,
 *   so a DFS from `c` that avoids them sees exactly the current
 *   component. `cpar` is the centroid tree. `anc[v]` lists v's
 *   centroid ancestors with their distance to v, root first, ending
 *   at $(v, 0)$; just `go([](int) {})` builds it. `go()` starts at
 *   vertex $0$; forest: `go(solve, v)` for each `v` not yet `removed`.
 * Time: $O(n log n)$ plus the work in `solve`; `anc` is $O(n log n)$
 */
#pragma once
struct Centroid {
  vector<vi> g;
  vi siz, cpar;
  vector<bool> removed;
  vector<vector<pii>> anc;
  Centroid(const vector<vi>& g) : g(g), siz(sz(g)),
      cpar(sz(g), -1), removed(sz(g)), anc(sz(g)) {}
  int calc(int v, int p) {
    siz[v] = 1;
    for (int u : g[v])
      if (u != p && !removed[u]) siz[v] += calc(u, v);
    return siz[v];
  }
  int find(int v, int p, int tot) {
    for (int u : g[v])
      if (u != p && !removed[u] && 2 * siz[u] > tot)
        return find(u, v, tot);
    return v;
  }
  void dists(int v, int p, int c, int d) {
    anc[v].push_back({c, d});
    for (int u : g[v])
      if (u != p && !removed[u]) dists(u, v, c, d + 1);
  }
  template <class F>
  void go(F solve, int v = 0, int p = -1) {
    int c = find(v, -1, calc(v, -1));
    cpar[c] = p, dists(c, -1, c, 0);
    solve(c), removed[c] = true;
    for (int u : g[c])
      if (!removed[u]) go(solve, u, c);
  }
};
// --- uses ---
// Number of vertex pairs at distance at most K.
ll pathsUpTo(const vector<vi>& g, int K) {
  Centroid cd(g);
  ll ans = 0;
  auto pairs = [&](vi& d) { // i < j, d_i + d_j <= K
    sort(all(d));
    ll r = 0;
    for (int i = 0, j = sz(d) - 1; i < j;)
      if (d[i] + d[j] <= K) r += j - i++;
      else --j;
    return r;
  };
  auto dfs = [&](auto& self, int v, int p, int d, vi& out)
      -> void {
    out.push_back(d);
    for (int u : g[v])
      if (u != p && !cd.removed[u])
        self(self, u, v, d + 1, out);
  };
  cd.go([&](int c) {
    vi every{0};
    for (int u : g[c])
      if (!cd.removed[u]) {
        vi sub;
        dfs(dfs, u, c, 1, sub);
        ans -= pairs(sub);
        every.insert(every.end(), all(sub));
      }
    ans += pairs(every);
  });
  return ans;
}
// Mark vertices; distance to the nearest marked one.
// O(log n) each. query is >= 1e9 if nothing is marked.
struct Nearest {
  Centroid cd;
  vi best;
  Nearest(const vector<vi>& g)
      : cd(g), best(sz(g), 1e9) { cd.go([](int) {}); }
  void mark(int v) {
    for (auto [c, d] : cd.anc[v]) best[c] = min(best[c], d);
  }
  int query(int v) {
    int r = 1e9;
    for (auto [c, d] : cd.anc[v]) r = min(r, best[c] + d);
    return r;
  }
};
