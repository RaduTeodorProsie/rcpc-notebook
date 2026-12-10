// LPs on which the textbook pivot rule cycles, and scaling of large ones.
#include "numerical/simplex.h"
#include "testlib.h"
int main() {
  vd x;
  double v = LP({{.25, -8, -1, 9}, {.5, -12, -.5, 3}, {0, 0, 1, 0}}, {0, 0, 1},
                {.75, -20, .5, -6}).solve(x);
  CHECK(fabs(v - 1.25) < 1e-6);
  v = LP({{.5, -5.5, -2.5, 9}, {.5, -1.5, -.5, 1}, {1, 0, 0, 0}}, {0, 0, 1},
         {10, -57, -9, -24}).solve(x);  // Chvatal
  CHECK(fabs(v - 1) < 1e-6);
  rep(it, 0, 3000) {  // two equalities with a known solution, scaled
    double p = (double)rnd(0, 100000000), q = (double)rnd(0, 100000000);
    vector<vd> A; vd b;
    ll a1 = rnd(1, 9), a2 = rnd(1, 9), a3 = rnd(1, 9), a4 = rnd(1, 9);
    if (a1 * a4 == a2 * a3) continue;
    for (auto [s, t] : {pair<ll, ll>{a1, a2}, {a3, a4}}) for (int g : {1, -1}) {
      double k = (double)max(s, t);
      A.push_back({g * s / k, g * t / k}), b.push_back(g * (s * p + t * q) / k);
    }
    double B = 1;
    for (double y : b) B = max(B, fabs(y));
    for (double& y : b) y /= B;
    v = LP(A, b, {1, 1}).solve(x);
    CHECK(fabs(v * B - (p + q)) < 1e-6 * (1 + p + q), "it=%d", it);
  }
}
