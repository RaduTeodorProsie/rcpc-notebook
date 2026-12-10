/**
 * Name: Segment tree beats
 * Description: On $[l, r)$: `chmin` ($a_i = min(a_i, v)$),
 *   `chmax`, `add`; `query` gives sum, max and min. A node keeps,
 *   for $a$ (side 0) and for $-a$ (side 1), the max, how often it
 *   occurs and the strict second max; `chmax(v)` is chmin of side
 *   1 by $-v$. In `go`, the break condition stops when the update
 *   cannot change the node (`mx <= v`). The tag condition
 *   (`mx2 < v`) holds when it changes only the copies of the
 *   max: then the sum moves by `(mx - v) * c` and the node is
 *   fixed in $O(1)$; otherwise recurse. Other beats problems keep
 *   this split, e.g. range `%= m` (no `add`): break if `mx < m`, tag only if
 *   `mx == mn` (a constant node: add the difference).
 * Time: amortized $O(log^2 n)$, $O(log n)$ without `add`
 */
#pragma once
struct Beats {
  static constexpr ll INF = LLONG_MAX / 4;
  struct S { ll mx = -INF, mx2 = -INF; int c = 0; };
  struct N { ll sum = 0, add = 0; int len = 0; S s[2]; };
  int n; vector<N> t;
  Beats(const vector<ll>& a) : n(sz(a)), t(4 * n) {
    if (n) build(1, 0, n, a);
  }
  void build(int x, int lo, int hi, const vector<ll>& a) {
    if (hi - lo == 1) return void(t[x] = {a[lo], 0, 1,
        {{a[lo], -INF, 1}, {-a[lo], -INF, 1}}});
    int m = (lo + hi) / 2;
    build(2 * x, lo, m, a), build(2 * x + 1, m, hi, a);
    pull(x);
  }
  S mrg(S a, S b) {
    if (a.mx < b.mx) swap(a, b);
    if (a.mx > b.mx) return {a.mx, max(a.mx2, b.mx), a.c};
    return {a.mx, max(a.mx2, b.mx2), a.c + b.c};
  }
  void pull(int x) {
    N &a = t[2 * x], &b = t[2 * x + 1], &c = t[x];
    c.sum = a.sum + b.sum, c.len = a.len + b.len;
    rep(k, 0, 2) c.s[k] = mrg(a.s[k], b.s[k]);
  }

  // k = 0, 1: chmin of side k (tag condition holds), 2: add
  void tag(int x, int k, ll v) {
    N& a = t[x];
    if (k == 2) {
      a.sum += v * a.len, a.add += v;
      for (S& s : a.s)
        s.mx += v, s.mx2 += s.mx2 > -INF ? v : 0, v = -v;
      return;
    }
    S &s = a.s[k], &o = a.s[!k];
    a.sum += (k ? s.mx - v : v - s.mx) * s.c;
    if (o.mx == -s.mx) o.mx = -v;
    else if (o.mx2 == -s.mx) o.mx2 = -v;
    s.mx = v;
  }
  void push(int x) {
    N& a = t[x];
    for (int c : {2 * x, 2 * x + 1}) {
      if (a.add) tag(c, 2, a.add);
      rep(k, 0, 2) if (t[c].s[k].mx > a.s[k].mx)
        tag(c, k, a.s[k].mx);
    }
    a.add = 0;
  }
  array<ll, 3> go(int k, int l, int r, ll v, int x = 1,
                  int lo = 0, int hi = -1) {
    if (hi < 0) hi = n; // root; updates ignore the result
    N& a = t[x];
    if (r <= lo || hi <= l || (k < 2 && a.s[k].mx <= v))
      return {0, -INF, INF}; // break
    if (l <= lo && hi <= r && (k == 2 || a.s[k].mx2 < v))
      return tag(x, k, v),
             array{a.sum, a.s[0].mx, -a.s[1].mx};
    push(x);
    int m = (lo + hi) / 2;
    auto p = go(k, l, r, v, 2 * x, lo, m),
         q = go(k, l, r, v, 2 * x + 1, m, hi);
    pull(x);
    return {p[0] + q[0], max(p[1], q[1]), min(p[2], q[2])};
  }
  void chmin(int l, int r, ll v) { go(0, l, r, v); }
  void chmax(int l, int r, ll v) { go(1, l, r, -v); }
  void add(int l, int r, ll v) { go(2, l, r, v); }
  array<ll, 3> query(int l, int r) {
    return go(2, l, r, 0);
  }
};
