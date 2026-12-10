// Extreme and negative arguments.
#include "number-theory/floorsum.h"
#include "number-theory/dlog.h"
#include "number-theory/gauss.h"
#include "number-theory/sieve.h"
#include "number-theory/crt.h"
#include "number-theory/pollard.h"
#include "number-theory/sqrtmod.h"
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
  rep(it, 0, 400) {  // gauss: singular integer systems with large solutions, scaled as described
    int m = (int)rnd(2, it % 10 ? 30 : 80), rk = (int)rnd(1, m), n = m + (int)rnd(0, 5);
    double X = array<double, 3>{10, 1000, 1000000}[it % 3], B = 1;
    vector<vector<double>> a(n, vector<double>(m + 1));
    vector<double> x(m), y;
    for (auto& v : x) v = (double)rnd(-(ll)X, (ll)X);
    rep(i, 0, n) {
      ll p = rnd(0, rk - 1), q = rnd(0, rk - 1), f = rnd(-3, 3), g = rnd(-3, 3);
      rep(j, 0, m) {
        a[i][j] = i < rk ? (double)rnd(-100, 100) : (double)f * a[p][j] + (double)g * a[q][j];
        a[i][m] += a[i][j] * x[j];
      }
    }
    shuffle(all(a), trng);
    for (auto& r : a) {
      double big = 0;
      rep(j, 0, m) big = max(big, fabs(r[j]));
      if (big > 0) for (auto& v : r) v /= big;
      B = max(B, fabs(r[m]));
    }
    for (auto& r : a) r[m] /= B;
    int got = gauss(a, y);
    CHECK(got >= 0 && got <= rk && got >= rk - 1, "it=%d got %d rank %d", it, got, rk);
    for (auto& r : a) {
      double s = 0;
      rep(j, 0, m) s += r[j] * y[j];
      CHECK(fabs(s - r[m]) < 1e-9, "it=%d", it);
    }
    a.push_back(a[0]), a.back()[m] += 1 / B;  // a contradiction
    CHECK(gauss(a, y) == -1, "it=%d", it);
  }
  rep(it, 0, 100000) {  // crt: lcm just below 2^63, shared factors, negative residues
    ll g = it % 2 ? rnd(1, 1000) : 1, m = g * rnd(1, 3000000000 / g), n = g * rnd(1, 3000000000 / g);
    ll l = m / __gcd(m, n) * n, x0 = rnd(0, l - 1), a = x0 % m - m * rnd(0, 1), b = x0 % n - n * rnd(0, 1);
    auto [x, y] = crt(a, m, b, n);
    CHECK(x == x0 && y == l, "it=%d", it);
    ll h = __gcd(m, n);
    if (h > 1) CHECK(crt(a, m, b + rnd(1, h - 1), n).first == -1);
  }
  auto prime = [](ll lo, ll hi) {
    ll p = rnd(lo, hi);
    while (!isPrime(p)) ++p;
    return p;
  };
  rep(it, 0, 300) {  // rho: powers, close primes, many factors, Carmichael numbers
    ll p = prime(3, 2000000), q = prime(1 << 20, 1 << 30), r = q + 1;
    while (!isPrime(r)) ++r;
    vector<vector<ull>> want{{(ull)p, (ull)p, (ull)p}, {(ull)q, (ull)q}, {(ull)q, (ull)r}, {2, 2, 3, (ull)q, (ull)q}};
    ll k = rnd(1, 100000);
    if (isPrime(6 * k + 1) && isPrime(12 * k + 1) && isPrime(18 * k + 1))
      want.push_back({ull(6 * k + 1), ull(12 * k + 1), ull(18 * k + 1)});
    for (auto w : want) {
      ull n = 1;
      for (ull f : w) n *= f;
      sort(all(w));
      CHECK(factor(n) == w && !isPrime(n), "n=%llu", n);
    }
  }
  rep(it, 0, 3000) {  // square roots modulo large primes, also with a high power of 2 in p - 1
    ll p = it % 3 ? prime(2, it % 3 == 1 ? 1000 : 4000000000000000000) : array<ll, 3>{998244353, 4179340454199820289, 1945555039024054273}[it / 3 % 3];
    ll a = rnd(0, p - 1), r = sqrtMod(a, p);
    bool sq = a == 0 || p == 2 || powm(a, (p - 1) / 2, p) == 1;
    CHECK((r >= 0) == sq && (r < 0 || (r < p && mulm(r, r, p) == (ull)a)), "a=%lld p=%lld", a, p);
    ll s = mulm(a, a, p), t = sqrtMod(s, p);
    CHECK(t == a || t == p - a || (a == 0 && t == 0));
  }
  sieve(200000);  // against factoring each number
  rep(i, 2, 200001) if (i < 3000 || !rnd(0, 20)) {
    auto f = factor(i);
    ll ph = i, m = 1;
    rep(j, 0, sz(f)) {
      if (j && f[j] == f[j - 1]) m = 0;
      else ph = ph / f[j] * (f[j] - 1), m = -m;
    }
    CHECK(lp[i] == (int)f[0] && phi[i] == ph && mu[i] == m, "i=%d", i);
  }
  sieve(0), sieve(1);
}
