// Larger sizes and values near the documented limits, against plain arrays.
#include "data-structures/beats.h"
#include "data-structures/cht.h"
#include "data-structures/kst.h"
#include "data-structures/lichao.h"
#include "data-structures/treap.h"
#include "data-structures/lazy.h"
#include "graph/linkcut.h"
#include "testlib.h"
using L = __int128;
int main() {
  rep(it, 0, 60) {  // beats: few distinct values (ties) or huge ones, uneven sizes
    int n = rnd(1, 400);
    ll V = array<ll, 4>{1, 3, 1000, 1000000000000}[it % 4];
    auto a = rvec(n, -V, V);
    Beats b(a);
    rep(q, 0, 2000) {
      int l = rnd(0, n - 1), r = rnd(l + 1, n), k = rnd(0, 4);
      if (!rnd(0, 3)) l = 0, r = n;
      ll v = rnd(-V, V);
      if (k == 0) { b.chmin(l, r, v); rep(i, l, r) a[i] = min(a[i], v); }
      if (k == 1) { b.chmax(l, r, v); rep(i, l, r) a[i] = max(a[i], v); }
      if (k == 2) { b.add(l, r, v); rep(i, l, r) a[i] += v; }
      if (k > 2) {
        auto g = b.query(l, r);
        CHECK(g[0] == accumulate(a.begin() + l, a.begin() + r, 0LL), "it=%d q=%d", it, q);
        CHECK(g[1] == *max_element(a.begin() + l, a.begin() + r) && g[2] == *min_element(a.begin() + l, a.begin() + r));
      }
    }
  }
  rep(it, 0, 60) {  // kinetic: many ties, winners that change often, values up to 10^18
    int n = rnd(1, 300);
    ll A = array<ll, 3>{2, 1000, 1000000}[it % 3], B = array<ll, 3>{5, 1000000, 400000000000000000}[it / 3 % 3];
    vector<KST::Ln> v(n);
    for (auto& [a, b] : v) a = rnd(-A, A), b = rnd(-B, B);
    KST t(v);
    rep(q, 0, 2000) {
      int l = rnd(0, n - 1), r = rnd(l + 1, n), k = rnd(0, 4);
      if (!rnd(0, 2)) l = 0, r = n;
      if (k < 2) {
        ll d = rnd(0, 3) ? rnd(0, 4) : rnd(0, 1000000);
        rep(i, l, r) v[i].b += v[i].a * d;
        t.heat(l, r, d);
        rep(i, l, r) if (llabs(v[i].b) > (ll)9e17) v[i] = {rnd(-A, A), rnd(-B, B)}, t.set(i, v[i]);
      } else if (k == 2) {
        v[l] = rnd(0, 3) ? KST::Ln{rnd(-A, A), rnd(-B, B)} : KST::Ln{0, -(ll)1e18};
        t.set(l, v[l]);
      } else {
        ll w = LLONG_MIN;
        rep(i, l, r) w = max(w, v[i].b);
        CHECK(t.query(l, r) == w, "it=%d q=%d", it, q);
      }
    }
  }
  rep(it, 0, 600) {  // line container: |m| up to 4e18, far queries, equal slopes, common points
    CHT c;
    vector<pair<ll, ll>> ls;
    ll K = array<ll, 4>{3, 1000, 1000000000, 1000000000000}[it % 4], X = min(1000000000000LL, (ll)2e18 / K);
    ll Mx = array<ll, 3>{10, 1000000000000000000, 4000000000000000000}[rnd(0, 2)], px = rnd(-X, X), py = rnd(-10, 10);
    rep(q, 0, 150) {
      if (ls.empty() || rnd(0, 1)) {
        ll k = rnd(-K, K), m = rnd(-Mx, Mx);
        if (Mx == 10) m = py - k * px;  // all through (px, py)
        c.add(k, m), ls.push_back({k, m});
      }
      ll x = rnd(0, 1) ? rnd(-X, X) : px + rnd(-2, 2);
      L w = -((L)1 << 100);
      for (auto [k, m] : ls) w = max(w, (L)k * x + m);
      if (w <= LLONG_MAX && w >= LLONG_MIN) CHECK(c.query(x) == (ll)w, "it=%d", it);
    }
  }
  rep(it, 0, 300) {  // Li Chao far from 0 with values near 4e18
    int lo = array<int, 3>{-1000000000, 999999000, -500}[it % 3], hi = lo + rnd(1, 1000);
    LiChao t(lo, hi);
    vector<tuple<ll, ll, int, int>> ls;
    ll K = it % 2 ? 2000000000 : 5, Mx = it % 2 ? 2000000000000000000 : 20;
    rep(q, 0, 100) {
      ll k = rnd(-K, K), m = it % 4 ? rnd(-Mx, Mx) : -k * lo;
      int a = rnd(lo, hi), b = rnd(lo, hi);
      if (a > b) swap(a, b);
      if (rnd(0, 1)) t.addSeg({k, m}, a, b);
      else t.add({k, m}), a = lo, b = hi;
      ls.push_back({k, m, a, b});
      int x = rnd(0, 1) ? rnd(lo, hi - 1) : rnd(0, 1) ? lo : hi - 1;
      ll w = LLONG_MIN / 2;
      for (auto [k2, m2, l, r] : ls) if (l <= x && x < r) w = max(w, k2 * x + m2);
      CHECK(t.query(x) == w, "it=%d", it);
    }
  }
  rep(it, 0, 20) {  // treap: large ranges, so lazies are pushed through deep trees
    Node* t = nullptr;
    vector<ll> a = rvec(rnd(1, 2000), -1e15, 1e15);
    for (ll v : a) t = insert(t, size(t), v);
    rep(q, 0, 2000) {
      int l = rnd(0, sz(a)), r = rnd(0, sz(a));
      if (l > r) swap(l, r);
      int k = rnd(0, 3);
      if (k < 2) t = reverse(t, l, r), reverse(a.begin() + l, a.begin() + r);
      if (k == 2) CHECK(rangeSum(t, l, r) == accumulate(a.begin() + l, a.begin() + r, 0LL));
      if (k == 3 && l < sz(a)) t = erase(t, l), a.erase(a.begin() + l);
    }
  }
  rep(it, 0, 60) {  // lazy segment tree, large
    int n = rnd(1, 700);
    auto a = rvec(n, -1e12, 1e12);
    vector<Lazy::T> in(n);
    rep(i, 0, n) in[i] = {a[i], a[i], 1};
    Lazy s(in);
    rep(q, 0, 1500) {
      int l = rnd(0, n - 1), r = rnd(l + 1, n);
      ll v = rnd(-1e12, 1e12);
      if (rnd(0, 1)) { s.update(l, r, v); rep(i, l, r) a[i] += v; continue; }
      auto g = s.query(l, r);
      CHECK(g.sum == accumulate(a.begin() + l, a.begin() + r, 0LL) && g.mn == *min_element(a.begin() + l, a.begin() + r));
    }
  }
  rep(it, 0, 12) {  // link-cut on a tree that stays large: every answer from a fresh rooted walk
    int n = rnd(100, 300);
    LCT t(n);
    vector<ll> val(n);
    vector<pii> es;
    vi par(n), dep(n);
    auto build = [&](int root) {
      vector<vi> g(n);
      for (auto [a, b] : es) g[a].push_back(b), g[b].push_back(a);
      vi st{root};
      fill(all(par), -2), par[root] = -1, dep[root] = 0;
      while (sz(st)) {
        int v = st.back();
        st.pop_back();
        for (int u : g[v]) if (par[u] == -2) par[u] = v, dep[u] = dep[v] + 1, st.push_back(u);
      }
    };
    rep(i, 1, n) es.push_back({i, it % 2 ? i - 1 : (int)rnd(0, i - 1)}), t.link(i, es.back().second);
    rep(q, 0, 4000) {
      int k = rnd(0, 3), u = rnd(0, n - 1), v = rnd(0, n - 1), r = rnd(0, n - 1);
      build(r);
      if (k == 0) {  // move an edge, the tree stays connected
        int i = rnd(0, sz(es) - 1);
        auto [a, b] = es[i];
        t.cut(a, b);
        swap(es[i], es.back()), es.pop_back();
        build(a);
        if (par[v] == -2) swap(u, v);  // try to reconnect through random ends
        int x = par[u] != -2 ? u : a, y = par[v] == -2 ? v : b;
        CHECK(!t.connected(x, y) && !t.connected(a, b));
        t.link(x, y), es.push_back({x, y});
        continue;
      }
      int a = u, b = v;
      ll s = 0, d = rnd(-1e9, 1e9);
      auto visit = [&](int x) { s += val[x]; if (k == 1) val[x] += d; };
      while (a != b) dep[a] > dep[b] ? (visit(a), a = par[a]) : (visit(b), b = par[b]);
      visit(a);
      if (k == 1) t.update(u, v, d);
      if (k == 2) CHECK(t.query(u, v) == s, "it=%d q=%d", it, q);
      if (k == 3) CHECK(t.lca(u, v, r) == a, "it=%d q=%d", it, q);
    }
  }
}
