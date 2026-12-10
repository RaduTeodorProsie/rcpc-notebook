// subsetConv against brute force, and the set-partition recipe.
#include "convolution/subsetconv.h"
#include "testlib.h"
int main() {
  rep(it, 0, 200) {
    int N = 1 << rnd(0, 7);
    vector<mint> a(N), b(N);
    rep(i, 0, N) a[i] = rnd(0, MOD - 1), b[i] = rnd(0, MOD - 1);
    auto c = subsetConv(a, b);
    rep(m, 0, N) {
      mint w = 0;
      rep(s, 0, N) if ((s & m) == s) w += a[s] * b[m ^ s];
      CHECK(c[m].v == w.v);
    }
    vector<mint> f{1}, F(N);
    for (int h = 1; h < N; h *= 2) {
      auto t = subsetConv(f, vector<mint>(b.begin() + h, b.begin() + 2 * h));
      f.insert(f.end(), all(t));
    }
    F[0] = 1;  // the part holding the highest bit, then the rest
    rep(m, 1, N) rep(s, 1, N)
      if ((s & m) == s && __lg(s) == __lg(m)) F[m] += b[s] * F[m ^ s];
    rep(m, 0, N) CHECK(f[m].v == F[m].v);
  }
}
