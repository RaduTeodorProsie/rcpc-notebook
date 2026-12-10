// Doubles against exact integer arithmetic, on the degenerate inputs contests like:
// concurrent and parallel lines, exact tangency, points on the boundary, big coordinates.
#include "geometry/halfplane.h"
#include "geometry/circles.h"
#include "geometry/polycircle.h"
#include "geometry/polycut.h"
#include "geometry/polygon.h"
#include "geometry/hull.h"
#include "geometry/closest.h"
#include "geometry/minkowski.h"
#include "testlib.h"
using L = __int128;
using Pl = P<ll>;
Pd dbl(Pl p) { return {(double)p.x, (double)p.y}; }
double areaRel(const vector<Pd>& v) {  // relative to v[0]: no cancellation far from the origin
  double s = 0;
  rep(i, 0, sz(v)) s += (v[i] - v[0]).cross(v[(i + 1) % sz(v)] - v[0]);
  return s / 2;
}
// Vertices of the intersection, exactly: feasible pairwise intersections (x / w, y / w).
vector<Pd> exactVertices(const vector<pair<Pl, Pl>>& ls) {
  struct E { L a, b, c; };  // a x + b y + c >= 0
  vector<E> e;
  for (auto [p, q] : ls) {
    L dx = q.x - p.x, dy = q.y - p.y;
    e.push_back({-dy, dx, dy * p.x - dx * p.y});
  }
  set<array<L, 3>> vs;
  rep(i, 0, sz(e)) rep(j, 0, i) {
    L w = e[i].a * e[j].b - e[i].b * e[j].a;
    if (w == 0) continue;
    L x = e[i].b * e[j].c - e[i].c * e[j].b, y = e[i].c * e[j].a - e[i].a * e[j].c;
    if (w < 0) w = -w, x = -x, y = -y;
    bool ok = true;
    for (auto& h : e) ok &= h.a * x + h.b * y + h.c * w >= 0;
    if (!ok) continue;
    L a = x < 0 ? -x : x, b = w;  // gcd of all three
    while (b) swap(a %= b, b);
    b = y < 0 ? -y : y;
    while (b) swap(a %= b, b);
    vs.insert({x / a, y / a, w / a});
  }
  vector<Pd> r;
  for (auto& v : vs) r.push_back({(double)v[0] / (double)v[2], (double)v[1] / (double)v[2]});
  return r;
}
int main() {
  int kinds[3] = {};
  rep(it, 0, 60000) {
    ll M = array<ll, 6>{3, 10, 100, 1000, 10000, 1000000}[it % 6], B = M * array<ll, 3>{1, 10, 1000}[rnd(0, 2)];
    vector<pair<Pl, Pl>> ls{{{-B, -B}, {B, -B}}, {{B, -B}, {B, B}}, {{B, B}, {-B, B}}, {{-B, B}, {-B, -B}}};
    int k = rnd(1, 7), style = rnd(0, 3);
    Pl c{rnd(-M / 2, M / 2), rnd(-M / 2, M / 2)};
    rep(i, 0, k) {
      Pl p{rnd(-M, M), rnd(-M, M)}, q{rnd(-M, M), rnd(-M, M)};
      if (style == 1) p = c;                          // all through one point
      if (style == 2 && p.cross(q, c) < 0) swap(p, q);  // all contain c: never empty
      if (style == 3) {                               // parallel, either direction
        Pl d = ls.back().second - ls.back().first;
        q = rnd(0, 1) ? p + d : p - d;
      }
      if (!(p == q)) ls.push_back({p, q});
    }
    vector<Pd> v = exactVertices(ls);
    vector<HP> H, wide;
    for (auto [p, q] : ls) {
      H.push_back(HP(dbl(p), dbl(q)));
      Pd d = dbl(q) - dbl(p), s = d.perp() * (-1e-7 / d.len());
      wide.push_back(HP(dbl(p) + s, dbl(q) + s));
    }
    shuffle(all(H), trng);
    auto r = halfPlanes(H);
    ++kinds[min(sz(v), 3) == 3 ? 2 : sz(v) > 0];
    CHECK(r.empty() == (sz(v) < 3), "it=%d: %d exact vertices, got %d", it, sz(v), sz(r));
    // the advice in the description: points and segments count after widening
    if (M <= 100) CHECK(halfPlanes(wide).empty() == v.empty(), "it=%d wide", it);
    if (r.empty()) continue;
    Pd m{0, 0};
    for (Pd p : v) m = m + (p - v[0]) * (1.0 / sz(v));
    m = m + v[0];
    sort(all(v), [&](Pd a, Pd b) { return atan2(a.y - m.y, a.x - m.x) < atan2(b.y - m.y, b.x - m.x); });
    double want = areaRel(v), got = areaRel(r);
    CHECK(fabs(got - want) <= 1e-6 * max(1.0, want), "it=%d got %.9g want %.9g", it, got, want);
    CHECK(sz(r) == sz(v), "it=%d: %d vertices, want %d", it, sz(r), sz(v));
  }
  CHECK(min({kinds[0], kinds[1], kinds[2]}) > 3000, "%d %d %d", kinds[0], kinds[1], kinds[2]);
  rep(it, 0, 100) {  // the edges of a big convex polygon, some of them repeated
    ll C = it % 2 ? 1000000 : 1000;
    vector<Pl> p(2000);
    for (auto& q : p) {
      double a = rndd(0, 2 * M_PI);
      q = {llround((double)C * cos(a)), llround((double)C * sin(a))};
    }
    auto h = hull(p);
    vector<HP> H;
    vector<Pd> hd;
    rep(i, 0, sz(h)) {
      hd.push_back(dbl(h[i]));
      rep(t, 0, rnd(1, 2)) H.push_back(HP(dbl(h[i]), dbl(h[(i + 1) % sz(h)])));
    }
    shuffle(all(H), trng);
    auto r = halfPlanes(H);
    CHECK(sz(r) == sz(h) && fabs(areaRel(r) / areaRel(hd) - 1) < 1e-9, "it=%d %d %d", it, sz(r), sz(h));
  }
  rep(it, 0, 400000) {  // circle and line
    ll C = array<ll, 4>{5, 100, 10000, 1000000}[it % 4], r = rnd(1, C);
    Pl c{rnd(-C, C), rnd(-C, C)}, a{rnd(-C, C), rnd(-C, C)}, b{rnd(-C, C), rnd(-C, C)};
    if (it & 4) {  // exactly tangent: direction (u, v) with integer length h
      ll m = rnd(2, 12), k = rnd(1, m - 1), u = m * m - k * k, v = 2 * m * k, h = m * m + k * k;
      if (rnd(0, 1)) swap(u, v);
      if (rnd(0, 1)) u = -u;
      ll t = rnd(1, max(1LL, C / h)), s = rnd(-50, 50);
      r = h * t;
      Pl q{c.x - v * t, c.y + u * t}, d{u, v};
      a = q + d * s, b = a + d * rnd(1, 50);
    }
    if (a == b) continue;
    L l2 = (b - a).dist2(), x = (b - a).cross(c - a), disc = (L)r * r * l2 - x * x;
    auto v = circleLine(dbl(c), (double)r, dbl(a), dbl(b));
    CHECK(v.empty() == (disc < 0), "it=%d", it);
    if (v.empty()) continue;
    CHECK(fabs((v[1] - v[0]).len() / 2 - sqrt((double)disc / (double)l2)) < (C <= 10000 ? 1e-6 : 1e-4), "it=%d", it);
    for (Pd p : v) {
      CHECK(fabs((p - dbl(c)).len() - (double)r) < 1e-7, "it=%d", it);
      CHECK(fabs(dbl(b - a).cross(p - dbl(a))) / (b - a).len() < 1e-7, "it=%d", it);
    }
  }
  rep(it, 0, 100000) {  // polygon and circle: cutting the polygon must not change the total
    ll C = array<ll, 4>{5, 100, 10000, 1000000}[it % 4];
    vector<Pl> q(rnd(3, 8));
    for (auto& p : q) p = {rnd(-C, C), rnd(-C, C)};
    q = hull(q);
    if (sz(q) < 3) continue;
    vector<Pd> p;
    for (auto a : q) p.push_back(dbl(a));
    Pd c = dbl({rnd(-C, C), rnd(-C, C)}), u = dbl({rnd(-C, C), rnd(-C, C)}), v = dbl({rnd(-C, C), rnd(-C, C)});
    double r = (double)rnd(1, C);
    int ty = rnd(0, 4);
    if (ty == 1) c = p[0];                           // centre at a vertex
    if (ty == 2 && !(p[1] == c)) r = (p[1] - c).len();  // a vertex on the circle
    if (ty == 3) r = 3.0 * (double)C;                // the circle contains the polygon
    if (rnd(0, 1)) u = c;                            // cut through the centre: vertices within 1e-15 of it
    if (u == v) continue;
    double all_ = polyCircle(p, c, r), S = (double)C * (double)C;
    CHECK(fabs(all_ - polyCircle(polyCut(p, u, v), c, r) - polyCircle(polyCut(p, v, u), c, r)) < 1e-9 * S, "it=%d", it);
    auto twice = p;  // repeated vertices change nothing
    twice.insert(twice.begin(), 2, p[0]), twice.push_back(p.back());
    CHECK(fabs(all_ - polyCircle(twice, c, r)) < 1e-9 * S, "it=%d", it);
    if (ty == 3) CHECK(fabs(all_ - areaRel(p)) < 1e-9 * S, "it=%d", it);
    double R = 10.0 * (double)C;                     // the polygon contains the circle
    CHECK(fabs(polyCircle({{-R, -R}, {R, -R}, {R, R}, {-R, R}}, c, r) / (M_PI * r * r) - 1) < 1e-9);
  }
  rep(it, 0, 40000) {  // minimum enclosing circle: optimal iff the touching points surround the centre
    double C = array<double, 5>{3, 100, 1e4, 1e6, 1e9}[it % 5];
    int col = rnd(0, 3);
    ll dx = rnd(-3, 3), dy = rnd(1, 3), t = (ll)C / 3;
    vector<Pd> v(rnd(1, 40));
    for (auto& p : v) {
      ll k = rnd(-t, t);
      double a = (double)rnd(0, 11) * M_PI / 6;
      if (col == 0) p = {(double)rnd(-(ll)C, (ll)C), (double)rnd(-(ll)C, (ll)C)};
      if (col == 1) p = dbl({k * dx, k * dy});              // collinear
      if (col == 2) p = {C * cos(a), C * sin(a)};           // on one circle
      if (col == 3) p = dbl({k * dx + rnd(0, 1), k * dy});  // almost collinear
    }
    auto [c, r] = mec(v);
    vector<double> ang;
    for (Pd p : v) {
      double d = (p - c).len();
      CHECK(d <= r * (1 + 1e-8), "it=%d", it);
      if (d >= r * (1 - 1e-7)) ang.push_back(atan2(p.y - c.y, p.x - c.x));
    }
    sort(all(ang));
    double gap = ang[0] + 2 * M_PI - ang.back();
    rep(i, 1, sz(ang)) gap = max(gap, ang[i] - ang[i - 1]);
    CHECK(r == 0 || gap <= M_PI + 1e-3, "it=%d col=%d gap %f", it, col, gap);
  }
  rep(it, 0, 100000) {  // integer functions at |coordinates| = 10^9, many points on the box
    ll C = it % 2 ? 1000000000 : rnd(1, 6);
    int J = rnd(0, 2), n = rnd(1, 12);
    auto co = [&]() -> ll {
      ll s = J ? 2 : 0, v = C - min(C, rnd(0, s));
      return J == 2 ? rnd(-C, C) : rnd(0, 1) ? v : -v;
    };
    vector<Pl> p(n);
    for (auto& q : p) q = {co(), co()};
    auto h = hull(p);
    int k = sz(h);
    ll far = 0, near_ = LLONG_MAX;
    rep(i, 0, n) rep(j, 0, i) far = max(far, (p[i] - p[j]).dist2()), near_ = min(near_, (p[i] - p[j]).dist2());
    CHECK(diameter2(h) == far);
    if (n > 1) CHECK(closestPair(p) == near_);
    rep(i, 0, k) for (auto q : p) CHECK(h[i].cross(h[(i + 1) % k], q) >= 0);
    if (k >= 3) rep(t, 0, 8) {
      Pl q = rnd(0, 1) ? Pl{co(), co()} : h[rnd(0, k - 1)];
      bool in = true, on = false;
      rep(i, 0, k) {
        ll s = h[i].cross(h[(i + 1) % k], q);
        in &= s >= 0, on |= s == 0;
      }
      CHECK(inConvex(h, q) == in && inside(h, q) == (in ? !on : -1));
    }
    vector<Pl> a(rnd(1, 8)), b(rnd(1, 8)), s;
    for (auto& q : a) q = {rnd(-C / 2, C / 2), rnd(-C / 2, C / 2)};
    for (auto& q : b) q = {rnd(-C / 2, C / 2), rnd(-C / 2, C / 2)};
    a = hull(a), b = hull(b);
    if (sz(a) < 2 || sz(b) < 2) continue;
    for (auto x : a) for (auto y : b) s.push_back(x + y);
    rotate(a.begin(), a.begin() + rnd(0, sz(a) - 1), a.end());  // any starting vertex
    rotate(b.begin(), b.begin() + rnd(0, sz(b) - 1), b.end());
    auto g = minkowski(a, b);  // itself a valid hull, only rotated
    rotate(g.begin(), min_element(all(g)), g.end());
    CHECK(g == hull(s), "it=%d", it);
  }
}
