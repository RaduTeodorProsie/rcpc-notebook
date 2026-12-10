// Simplex on zero-sum games (very degenerate, equalities, free variable): both players' LPs
// must give the same value, and the strategies must achieve it. FFT at its documented bound.
#include "numerical/simplex.h"
#include "convolution/fft.h"
#include "convolution/ntt.h"
#include "testlib.h"
// Row player's value: max v, sum p = 1, sum_i p_i M_ij >= v; v is free, so v = v1 - v2.
double game(const vector<vd>& M, vd& p) {
  int n = sz(M), m = sz(M[0]);
  vector<vd> A;
  vd b, c(n + 2), r(n + 2);
  c[n] = 1, c[n + 1] = -1;
  rep(j, 0, m) {
    rep(i, 0, n) r[i] = -M[i][j];
    r[n] = 1, r[n + 1] = -1;
    A.push_back(r), b.push_back(0);
  }
  rep(i, 0, n + 2) r[i] = i < n;
  A.push_back(r), b.push_back(1);
  for (auto& x : r) x = -x;
  A.push_back(r), b.push_back(-1);
  return LP(A, b, c).solve(p);
}
int main() {
  rep(it, 0, 3000) {
    int n = rnd(1, 25), m = rnd(1, 25), ty = rnd(0, 2);
    double V = array<double, 3>{1, 1000, 100000}[it % 3];
    vector<vd> M(n, vd(m)), T(m, vd(n));
    rep(i, 0, n) rep(j, 0, m) {
      M[i][j] = ty == 0 ? (double)rnd(-1, 1) * V : ty == 1 ? (double)rnd(-9, 9) / 9 * V : rndd(-V, V);
      T[j][i] = -M[i][j];
    }
    vd p, q;
    double v = game(M, p), u = -game(T, q), lo = 1e300, hi = -1e300;
    rep(j, 0, m) {
      double s = 0;
      rep(i, 0, n) s += p[i] * M[i][j];
      lo = min(lo, s);
    }
    rep(i, 0, n) {
      double s = 0;
      rep(j, 0, m) s += q[j] * M[i][j];
      hi = max(hi, s);
    }
    CHECK(fabs(u - v) < 1e-8 * V && fabs(lo - v) < 1e-8 * V && fabs(hi - v) < 1e-8 * V, "it=%d %f %f %f %f", it, u, v, lo, hi);
  }
  for (int lg : {8, 14, 18}) rep(ty, 0, 4) {  // sum |a_i b_j| = 3e14: still exact
    int n = 1 << lg, m = ty == 3 ? 50 : n;
    ll A = ty == 3 ? 1000000 : (ll)sqrt(3e14 / n), B = (ll)(3e14 / m / (double)A);
    vector<ll> a(n), b(m);
    for (auto& x : a) x = ty == 1 ? A : ty == 2 ? (rnd(0, 1) ? A : -A) : rnd(-A, A);
    for (auto& x : b) x = ty == 1 ? B : ty == 2 ? (rnd(0, 1) ? B : -B) : rnd(-B, B);
    auto r = fconv(a, b), x = conv<998244353>(a, b), y = conv<469762049>(a, b);
    rep(i, 0, sz(r)) CHECK((r[i] - x[i]) % 998244353 == 0 && (r[i] - y[i]) % 469762049 == 0, "lg=%d ty=%d", lg, ty);
  }
}
