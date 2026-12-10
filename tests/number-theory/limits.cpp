// Extreme and negative arguments.
#include "number-theory/floorsum.h"
#include "number-theory/dlog.h"
#include "number-theory/gauss.h"
#include "number-theory/sieve.h"
#include "testlib.h"
int main() {
  rep(it, 0, 100000) {  // floorSum: a, b down to -2^63
    ll n = rnd(0, 20), m = it % 2 ? rnd(1, 50) : rnd(1, 1LL << 62);
    ll a = ll(trng()) >> rnd(0, 60), b = it % 100 ? ll(trng()) >> rnd(0, 60) : LLONG_MIN;
    __int128 w = 0;
    rep(i, 0, n) {
      __int128 y = (__int128)a * i + b;
      w += y >= 0 ? y / m : -((-y + m - 1) / m);
    }
    bool fits = (__int128)((a % m + m) % m) * n + (b % m + m) % m < (__int128)1 << 64;
    if (fits && w <= LLONG_MAX && w >= LLONG_MIN) CHECK(floorSum(n, m, a, b) == (ll)w);
  }
  rep(m, 1, 30) rep(a, -m, m) rep(b, -m, m) {  // dlog: negative a, b
    ll want = -1, c = 1 % m;
    rep(k, 0, 2 * m + 2) {
      if ((c - b) % m == 0) { want = k; break; }
      c = (c * a % m + m) % m;
    }
    CHECK(dlog(a, b, m) == want, "%d %d %d", a, b, m);
  }
  rep(it, 0, 300) {  // gauss: tall consistent systems, rows scaled
    int m = (int)rnd(1, 30), n = m + (int)rnd(0, 15);
    ll M = it % 2 ? 1000000 : 1000;
    vector<double> x(m), y;
    for (auto& v : x) v = (double)rnd(-9, 9);
    vector<vector<double>> a(n, vector<double>(m + 1));
    for (auto& r : a) {
      double big = 0;
      rep(j, 0, m) {
        r[j] = (double)rnd(-M, M), r[m] += r[j] * x[j];
        big = max(big, fabs(r[j]));
      }
      if (big > 0) for (auto& v : r) v /= big;
    }
    CHECK(gauss(a, y) == m, "it=%d", it);
    rep(j, 0, m) CHECK(fabs(x[j] - y[j]) < 1e-5);
  }
  sieve(0), sieve(1);
}
