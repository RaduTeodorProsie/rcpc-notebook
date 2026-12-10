// Duplicate half-planes and exactly tangent circles at larger coordinates.
#include "geometry/halfplane.h"
#include "geometry/circles.h"
#include "testlib.h"
double area(const vector<Pd>& v) {
  double s = 0;
  rep(i, 0, sz(v)) s += v[i].cross(v[(i + 1) % sz(v)]);
  return s / 2;
}
int main() {
  int bad = 0;
  rep(it, 0, 20000) {
    double B = pow(10, (double)rnd(4, 7));
    vector<HP> H{{{-B, -B}, {B, -B}}, {{B, -B}, {B, B}}, {{B, B}, {-B, B}}, {{-B, B}, {-B, -B}}};
    int k = (int)rnd(1, 3);
    ll M = rnd(0, 1) ? 100 : 5000;
    vector<HP> add;
    while (sz(add) < k) {
      Pd p{(double)rnd(-M, M), (double)rnd(-M, M)}, q{(double)rnd(-M, M), (double)rnd(-M, M)};
      if ((q - p).len() > 0) add.push_back(HP(p, q));
    }
    for (auto& h : add) H.push_back(h);
    double once = area(halfPlanes(H));
    for (auto& h : add) H.push_back(h);
    shuffle(all(H), trng);
    double twice = area(halfPlanes(H));
    bad += !(fabs(once - twice) <= 1e-6 * B * B && once >= -1e-6 && once <= 4.0001 * B * B);
  }
  CHECK(bad == 0, "%d bad half-plane cases", bad);
  int tangent = 0;
  rep(it, 0, 300000) {  // Pythagorean offsets: distance exactly r1 + r2 or |r1 - r2|
    ll m = rnd(2, 70), n = rnd(1, m - 1), g = rnd(1, 4);
    ll dx = g * (m * m - n * n), dy = g * 2 * m * n, D = g * (m * m + n * n);
    double x = (double)rnd(-9999, 9999), y = (double)rnd(-9999, 9999);
    ll r2 = rnd(1, 20000), r1 = rnd(0, 1) && r2 < D ? D - r2 : D + r2;
    auto v = circleCircle({x, y}, (double)r1, {x + (double)dx, y + (double)dy}, (double)r2);
    if (sz(v) != 2 || (v[0] - v[1]).len() > 1e-6) ++tangent;
  }
  CHECK(tangent == 0, "%d bad tangent pairs", tangent);
}
