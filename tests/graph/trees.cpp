#include "graph/lca.h"
#include "graph/virtualtree.h"
#include "graph/hld.h"
#include "graph/hldorder.h"
#include "graph/centroid.h"
#include "testlib.h"
int main() {
  rep(it, 0, 300) {
    int n = rnd(1, 60), root = rnd(0, n - 1);
    auto g = rtree(n);
    vi par(n, -1), dep(n);
    {
      vi st{root}, seen(n);
      seen[root] = 1;
      while (sz(st)) {
        int v = st.back(); st.pop_back();
        for (int u : g[v]) if (!seen[u]) seen[u] = 1, par[u] = v, dep[u] = dep[v] + 1, st.push_back(u);
      }
    }
    auto naive = [&](int a, int b) {
      while (a != b) dep[a] > dep[b] ? a = par[a] : b = par[b];
      return a;
    };
    LCA l(g, root);
    HLD h(g, root);
    vector<ll> val = rvec(n, -100, 100);
    rep(q, 0, 100) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1), c = naive(a, b);
      CHECK(l.lca(a, b) == c && h.lca(a, b) == c);
      CHECK(l.dist(a, b) == dep[a] + dep[b] - 2 * dep[c]);
      CHECK(l.anc(c, a) && l.anc(c, b) && l.anc(a, a));
      CHECK(l.anc(a, b) == (c == a));
      {  // path in order
        vi want, left, right;
        for (int x = a; x != c; x = par[x]) left.push_back(x);
        for (int x = b; x != c; x = par[x]) right.push_back(x);
        want = left, want.push_back(c);
        want.insert(want.end(), right.rbegin(), right.rend());
        vi at(n), got;
        rep(v, 0, n) at[h.pos[v]] = v;
        pathInOrder(h, a, b, [&](int lo, int hi, bool rev) {
          if (rev) for (int i = hi - 1; i >= lo; --i) got.push_back(at[i]);
          else rep(i, lo, hi) got.push_back(at[i]);
        });
        CHECK(got == want);
      }
      for (bool edges : {false, true}) {
        ll want = 0;
        for (int x = a; x != c; x = par[x]) want += val[x];
        for (int x = b; x != c; x = par[x]) want += val[x];
        if (!edges) want += val[c];
        vector<ll> at(n);
        rep(v, 0, n) at[h.pos[v]] = val[v];
        ll got = 0;
        h.path(a, b, [&](int lo, int hi) { rep(i, lo, hi) got += at[i]; }, edges);
        CHECK(got == want);
      }
      // subtree range
      int v = rnd(0, n - 1);
      int cnt = 0;
      rep(u, 0, n) {
        bool inside = naive(u, v) == v;
        cnt += inside;
        CHECK(inside == (h.pos[v] <= h.pos[u] && h.pos[u] < h.pos[v] + h.siz[v]));
      }
      CHECK(cnt == h.siz[v]);
    }
    // virtual tree vs closure under LCA
    rep(q, 0, 30) {
      int k = rnd(1, n);
      vi vs;
      rep(i, 0, k) vs.push_back(rnd(0, n - 1));
      set<int> S(all(vs));
      for (int a : vs) for (int b : vs) S.insert(naive(a, b));
      auto vt = virtualTree(l, vs);
      set<int> got;
      for (auto [v, p] : vt) got.insert(v);
      CHECK(got == S);
      for (auto [v, p] : vt) {
        int want = -1;
        for (int x = par[v]; x >= 0; x = par[x]) if (S.count(x)) { want = x; break; }
        CHECK(p == want);
      }
    }
    // centroid: paths with at most K edges
    int K = rnd(0, n);
    ll want = 0;
    rep(a, 0, n) rep(b, a + 1, n) want += dep[a] + dep[b] - 2 * dep[naive(a, b)] <= K;
    CHECK(pathsUpTo(g, K) == want);
    Centroid cd(g);
    vi order;
    cd.go([&](int c) { order.push_back(c); });
    CHECK(sz(order) == n);
    // centroid tree depth is logarithmic
    rep(v, 0, n) {
      int d = 0;
      for (int x = v; x >= 0; x = cd.cpar[x]) ++d;
      CHECK(d <= __lg(n) + 2);
    }
    auto dist = [&](int a, int b) { return dep[a] + dep[b] - 2 * dep[naive(a, b)]; };
    // anc: centroid-tree ancestors, root first, with tree distances
    rep(v, 0, n) {
      vi want;
      for (int x = v; x >= 0; x = cd.cpar[x]) want.push_back(x);
      reverse(all(want));
      CHECK(sz(cd.anc[v]) == sz(want) && cd.anc[v].back() == pii(v, 0));
      rep(i, 0, sz(want)) CHECK(cd.anc[v][i] == pii(want[i], dist(v, want[i])));
    }
    // Nearest marked vertex
    Nearest nr(g);
    vi marked;
    rep(q, 0, 100) {
      int v = rnd(0, n - 1);
      if (rnd(0, 2) == 0) nr.mark(v), marked.push_back(v);
      int want = 1e9;
      for (int m : marked) want = min(want, dist(v, m));
      int got = nr.query(v);
      CHECK(marked.empty() ? got >= 1e9 : got == want);
    }
  }
}
