// The segment trees with an op that is neither commutative nor idempotent: max and + hide
// swapped operands and elements counted twice. Elements are maps x -> a x + b mod 10007.
#include "testlib.h"
const ll Q = 10007, NONE = LLONG_MIN / 2;
ll after(ll f, ll g) {  // first f, then g; encoded as a * Q + b
  if (f == NONE || g == NONE) return f == NONE ? g : f;
  return f / Q * (g / Q) % Q * Q + (f % Q * (g / Q) + g % Q) % Q;
}
#define max(a, b) after(a, b)
#include "data-structures/segtree.h"
#undef max
struct Map {  // stands in for ll in the persistent tree, whose op is a + b
  ll f;
  Map(ll x = 0) : f(x ? x : NONE) {}
  Map operator+(Map o) const { return after(f, o.f); }
  Map operator-(Map o) const { return f - o.f; }  // only so that kth compiles
  friend bool operator<(int k, Map o) { return k < o.f; }
  friend void operator-=(int& k, Map o) { k -= (int)o.f; }
};
#define ll Map
#include "data-structures/pst.h"
#undef ll
int main() {
  rep(it, 0, 500) {
    int n = rnd(1, 70);
    Seg s(n);
    PST p(n);
    vector<ll> a(n, NONE);
    vector<pair<int, vector<ll>>> ver{{0, a}};
    auto fold = [&](const vector<ll>& v, int l, int r) {
      ll w = NONE;
      rep(j, l, r) w = after(w, v[j]);
      return w;
    };
    rep(q, 0, 200) {
      int i = rnd(0, n - 1), l = rnd(0, n), r = rnd(0, n);
      if (l > r) swap(l, r);
      ll v = rnd(1, Q - 1) * Q + rnd(0, Q - 1);
      s.set(i, v), a[i] = v;
      CHECK(s.query(l, r) == fold(a, l, r));
      // maxRight must hand f exactly op(a[l..r)): stop after `len` set elements, counted by f itself
      int want = rnd(l, n);
      set<ll> good{NONE};
      rep(e, l, want + 1) good.insert(fold(a, l, e));
      int stop = l;
      while (stop < n && good.count(fold(a, l, stop + 1))) ++stop;
      if (stop == want) CHECK(min(n, s.maxRight(l, [&](ll x) {
        rep(e, l, want + 1) if (fold(a, l, e) == x) return true;
        return false;
      })) == want, "it=%d", it);
      auto [rt, b] = ver[rnd(0, sz(ver) - 1)];
      int nr = p.set(rt, i, v);
      b[i] = v, ver.push_back({nr, b});
      auto& [r2, b2] = ver[rnd(0, sz(ver) - 1)];
      CHECK(p.query(r2, l, r).f == fold(b2, l, r));
    }
  }
}
