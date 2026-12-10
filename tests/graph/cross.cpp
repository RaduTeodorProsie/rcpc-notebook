// Medium-sized graphs, where brute force is too slow: independent methods must agree.
#include "graph/blossom.h"
#include "graph/dinic.h"
#include "graph/mcmf.h"
#include "graph/dominator.h"
#include "graph/mincirc.h"
#include "graph/mincut.h"
#include "graph/hopcroft.h"
#include "graph/hungarian.h"
#include "graph/maxclique.h"
#include "graph/lowlink.h"
#include "numerical/simplex.h"
#include "common_graph.h"
#include "testlib.h"
// Maximum matching size = rank / 2 of a random skew-symmetric matrix on the edges (Tutte, Lovasz).
int tutte(int n, const vector<pii>& es) {
  const ll M = 998244353;
  vector<vector<ll>> a(n, vector<ll>(n));
  for (auto [u, v] : es) {
    ll x = rnd(1, M - 1);
    a[u][v] = x, a[v][u] = M - x;
  }
  int r = 0;
  rep(c, 0, n) {
    int p = r;
    while (p < n && !a[p][c]) ++p;
    if (p == n) continue;
    swap(a[p], a[r]);
    ll iv = 1, b = a[r][c];
    for (ll e = M - 2; e; e >>= 1, b = b * b % M) if (e & 1) iv = iv * b % M;
    rep(i, r + 1, n) if (a[i][c]) {
      ll f = a[i][c] * iv % M;
      rep(j, c, n) a[i][j] = (a[i][j] + (M - f) * a[r][j]) % M;
    }
    ++r;
  }
  return r / 2;
}
int main() {
  rep(it, 0, 1500) {  // general matching: nested blossoms need more than a dozen vertices
    int n = rnd(10, 70), ty = rnd(0, 3);
    vector<pii> es;
    if (ty == 0) es = rgraph(n, rnd(n / 2, 2 * n));
    if (ty == 1) rep(i, 1, n) es.push_back({i, rnd(max(0, i - 3), i - 1)}), es.push_back({i, max(0, i - 2)});
    if (ty == 2)  // random cactus of odd cycles with pendant vertices
      for (int v = 1; v < n;) {
        int len = 2 * rnd(0, 3), from = rnd(0, v - 1), last = from;
        if (len == 0) { es.push_back({from, v++}); continue; }
        rep(k, 0, len) if (v < n) es.push_back({last, v}), last = v++;
        if (last != from) es.push_back({last, from});
      }
    if (ty == 3) {  // dense odd blocks joined by few edges
      int s = 2 * rnd(1, 4) + 1;
      rep(i, 0, n) rep(j, i / s * s, i) if (rnd(0, 3)) es.push_back({i, j});
      for (auto e : rgraph(n, n / 6)) es.push_back(e);
    }
    erase_if(es, [](pii e) { return e.first == e.second; });
    vi perm(n);
    iota(all(perm), 0);
    shuffle(all(perm), trng), shuffle(all(es), trng);
    Blossom b(n);
    set<pii> E;
    for (auto& [x, y] : es) {
      x = perm[x], y = perm[y];
      b.addEdge(x, y), E.insert({x, y}), E.insert({y, x});
    }
    int r = b.solve(), cnt = 0;
    CHECK(r == tutte(n, es), "it=%d type %d n=%d got %d", it, ty, n, r);
    rep(v, 0, n) if (b.match[v] >= 0) {
      CHECK(b.match[b.match[v]] == v && E.count({v, b.match[v]}));
      ++cnt;
    }
    CHECK(cnt == 2 * r);
  }
  rep(it, 0, 1500) {  // dominators: sparse and layered graphs vs removing each vertex
    int n = rnd(10, 60), s = rnd(0, n - 1), ty = rnd(0, 2);
    vector<vi> g(n);
    vi perm(n);
    iota(all(perm), 0);
    shuffle(all(perm), trng);
    if (ty) rep(i, 1, n) g[perm[rnd(max(0, i - 4), i - 1)]].push_back(perm[i]);
    if (ty) s = perm[0];
    rep(i, 0, rnd(n / 4, 2 * n)) {
      int a = rnd(0, n - 1), b = ty == 2 ? (int)min(n - 1LL, a + rnd(1, 5)) : (int)rnd(0, n - 1);
      if (ty == 2 && !rnd(0, 3)) swap(a, b);
      g[perm[a]].push_back(perm[b]);
    }
    auto reach = [&](int ban) {
      vi r(n), st;
      if (s != ban) r[s] = 1, st = {s};
      while (sz(st)) {
        int v = st.back();
        st.pop_back();
        for (int u : g[v]) if (u != ban && !r[u]) r[u] = 1, st.push_back(u);
      }
      return r;
    };
    vi id = dominators(g, s), R = reach(-1);
    vector<vi> cut(n);
    rep(u, 0, n) cut[u] = reach(u);
    rep(v, 0, n) {
      CHECK((id[v] >= 0) == R[v]);
      if (!R[v] || v == s) continue;
      set<int> want, got;  // proper dominators of v = its proper ancestors in the tree
      rep(u, 0, n) if (u != v && !cut[u][v]) want.insert(u);
      for (int x = v; x != s;) got.insert(x = id[x]);
      CHECK(got == want, "it=%d v=%d", it, v);
    }
  }
  rep(it, 0, 400) {  // bipartite matching three ways, with Konig's cover
    int n = rnd(1, 60), m = rnd(1, 60), e = rnd(0, 3 * max(n, m));
    HK h(n, m);
    Dinic d(n + m + 2);
    Blossom b(n + m);
    vector<pii> es;
    rep(i, 0, e) {
      int x = rnd(0, n - 1), y = rnd(0, m - 1);
      h.addEdge(x, y), d.addEdge(x, n + y, 1), b.addEdge(x, n + y), es.push_back({x, y});
    }
    rep(i, 0, n) d.addEdge(n + m, i, 1);
    rep(i, 0, m) d.addEdge(n + i, n + m + 1, 1);
    int r = h.run();
    CHECK(r == d.flow(n + m, n + m + 1) && r == b.solve());
    auto [A, B2] = vertexCover(h);
    CHECK(sz(A) + sz(B2) == r);
    for (auto [x, y] : es) CHECK(count(all(A), x) || count(all(B2), y));
  }
  rep(it, 0, 200) {  // assignment vs min-cost flow, weights up to 10^12 and forbidden pairs
    int n = rnd(1, 25), m = rnd(n, 30);
    ll W = it % 3 == 0 ? 5 : it % 3 == 1 ? 1000000000 : 1000000000000, F = (ll)1e15;
    vector<vector<ll>> a(n, vector<ll>(m));
    MCMF f(n + m + 2);
    rep(i, 0, n) rep(j, 0, m) {
      a[i][j] = rnd(0, 4) ? rnd(-W, W) : F;
      if (a[i][j] != F) f.addEdge(i, n + j, 1, a[i][j]);
    }
    rep(i, 0, n) f.addEdge(n + m, i, 1, 0);
    rep(j, 0, m) f.addEdge(n + j, n + m + 1, 1, 0);
    auto [fl, co] = f.flow(n + m, n + m + 1);
    auto [c, mt] = hungarian(a);
    bool ok = true;
    ll sum = 0;
    rep(i, 0, n) ok &= a[i][mt[i]] != F, sum += a[i][mt[i]];
    CHECK(sum == c && set<int>(all(mt)).size() == (size_t)n);
    CHECK(ok == (fl == n), "it=%d", it);
    if (ok) CHECK(c == co, "it=%d %lld %lld", it, c, co);
  }
  int feas = 0;
  rep(it, 0, 600) {  // circulation with lower bounds and any costs vs linear programming
    int n = rnd(2, 9), m = rnd(n, 25);
    ll C = it % 2 ? 12 : 100000;
    MinCirc g(n);
    vector<array<ll, 5>> es;
    vector<vd> A;
    vd b, c(m), x;
    rep(i, 0, m) {
      ll lo = rnd(0, 3) ? 0 : rnd(0, C / 4), hi = lo + rnd(0, C);
      es.push_back({rnd(0, n - 1), rnd(0, n - 1), lo, hi, rnd(-9, 9)});
      auto [u, v, l, h, w] = es.back();
      g.addEdge((int)u, (int)v, l, h, w), c[i] = -(double)w;
      vd r(m);
      r[i] = 1, A.push_back(r), b.push_back((double)h);
      if (l) r[i] = -1, A.push_back(r), b.push_back(-(double)l);
    }
    rep(v, 0, n) for (int s : {1, -1}) {  // conservation, as two inequalities
      vd r(m);
      rep(i, 0, m) r[i] += s * ((es[i][0] == v) - (es[i][1] == v));
      A.push_back(r), b.push_back(0);
    }
    ll got = g.solve();
    double lp = LP(A, b, c).solve(x);
    if (got == LLONG_MAX) { CHECK(lp == -LP::inf, "it=%d lp %f", it, lp); continue; }
    ++feas;
    CHECK(fabs(-lp - (double)got) < 1e-7 * (double)C, "it=%d flow %lld lp %f", it, got, -lp);
    vector<ll> bal(n);
    ll cost = 0;
    rep(i, 0, m) {
      ll fl = g.flow(i);
      CHECK(es[i][2] <= fl && fl <= es[i][3]);
      bal[es[i][0]] -= fl, bal[es[i][1]] += fl, cost += fl * es[i][4];
    }
    CHECK(cost == got && count(all(bal), 0) == n);
  }
  CHECK(feas > 200 && feas < 590, "%d", feas);
  rep(it, 0, 150) {  // global min cut = lightest Gomory-Hu edge; pairs vs separate flows
    int n = rnd(2, 35), m = rnd(n, 5 * n);
    ll W = it % 2 ? 1000000000000 : 5;
    vector<vector<ll>> g(n, vector<ll>(n));
    vector<array<ll, 3>> es;
    for (auto [a, b] : rgraph(n, m)) {
      ll w = rnd(1, W);
      g[a][b] += w, g[b][a] += w, es.push_back({a, b, w});
    }
    auto [c, side] = minCut(g);
    auto tree = gomoryHu(n, es);
    ll mn = LLONG_MAX, cut = 0;
    for (auto [a, b, w] : tree) mn = min(mn, w);
    vi in(n);
    for (int v : side) in[v] = 1;
    for (auto [a, b, w] : es) if (in[a] != in[b]) cut += w;
    CHECK(c == mn && c == cut && sz(side) > 0 && sz(side) < n, "it=%d", it);
    rep(q, 0, 5) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1);
      if (a == b) continue;
      Dinic d(n);
      for (auto [x, y, w] : es) d.addEdge((int)x, (int)y, w, w);
      ll want = d.flow(a, b), got = LLONG_MAX;
      vector<ll> best(n, -1);
      best[a] = LLONG_MAX;
      rep(r, 0, n) for (auto [x, y, w] : tree) {
        if (best[x] >= 0 && best[y] < 0) best[y] = min(best[x], w);
        else if (best[y] >= 0 && best[x] < 0) best[x] = min(best[y], w);
      }
      got = best[b];
      CHECK(got == want, "it=%d", it);
    }
  }
  rep(it, 0, 300) {  // max clique vs plain recursion on the complement's independent sets
    int n = rnd(15, 32);
    double p = rndd(0.2, 0.9);
    vector<B> g(n);
    vector<unsigned> non(n);
    rep(i, 0, n) rep(j, 0, i)
      if (rndd(0, 1) < p) g[i][j] = g[j][i] = 1;
      else non[i] |= 1u << j, non[j] |= 1u << i;
    auto mis = [&](auto& self, unsigned s) -> int {  // independent in `non`
      if (!s) return 0;
      int v = __builtin_ctz(s), dv = -1;
      for (unsigned t = s; t; t &= t - 1) {
        int u = __builtin_ctz(t), d = __builtin_popcount(non[u] & s);
        if (d <= 1) return 1 + self(self, s & ~non[u] & ~(1u << u));
        if (d > dv) dv = d, v = u;
      }
      return max(self(self, s & ~(1u << v)), 1 + self(self, s & ~non[v] & ~(1u << v)));
    };
    vi c = MaxClique(g).run();
    CHECK(sz(c) == mis(mis, n == 32 ? ~0u : (1u << n) - 1), "it=%d", it);
    for (int a : c) for (int b : c) if (a != b) CHECK(g[a][b]);
  }
  rep(it, 0, 300) {  // bridges, cut vertices, and which edges share a biconnected component
    int n = rnd(5, 30), m = rnd(n - 2, n + n / 2);
    auto es = rgraph(n, m);
    Lowlink L(n, es);
    int base = components(n, es);
    rep(e, 0, m) CHECK(L.bridge[e] == (components(n, es, e) > base));
    vi comp(m, -1), id(m);
    rep(i, 0, sz(L.bcc)) for (int e : L.bcc[i]) {
      CHECK(comp[e] < 0);
      comp[e] = i;
    }
    // brute: edges at v are together iff their other ends stay connected without v
    iota(all(id), 0);
    function<int(int)> f = [&](int x) { return id[x] == x ? x : id[x] = f(id[x]); };
    rep(v, 0, n) {
      vi c(n, -1);
      rep(s, 0, n) if (s != v && c[s] < 0) {
        vi st{s};
        c[s] = s;
        while (sz(st)) {
          int x = st.back();
          st.pop_back();
          for (auto [u, e] : L.g[x]) if (u != v && c[u] < 0) c[u] = s, st.push_back(u);
        }
      }
      map<int, int> first;
      int parts = 0;
      for (auto [u, e] : L.g[v]) {
        auto [jt, fresh] = first.try_emplace(c[u], e);
        parts += fresh;
        id[f(e)] = f(jt->second);
      }
      CHECK(L.cut[v] == (parts > 1), "it=%d v=%d", it, v);
    }
    rep(a, 0, m) rep(b, 0, a) CHECK((comp[a] == comp[b]) == (f(a) == f(b)), "it=%d", it);
  }
}
