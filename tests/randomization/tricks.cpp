// Claims of tricks.typ: matching size = rank of a random matrix.
#include "number-theory/modint.h"
#include "number-theory/gauss.h"
#include "graph/blossom.h"
#include "graph/hopcroft.h"
#include "testlib.h"
double abs(mint x) { return x.v; }
int rk(const vector<vector<mint>>& m) {  // last column 0: gauss returns the rank
  auto a = m;
  for (auto& r : a) r.push_back(0);
  vector<mint> x;
  return gauss(a, x);
}
int main() {
  rep(it, 0, 500) {
    int n = (int)rnd(2, 9), k = (int)rnd(1, 9);
    Blossom b(n);
    HK h(n, k);
    vector<vector<mint>> T(n, vector<mint>(n)), E(n, vector<mint>(k));
    int d = (int)rnd(1, 5);
    rep(i, 0, n) rep(j, 0, i) if (!rnd(0, d)) {
      b.addEdge(i, j);
      T[i][j] = rnd(1, MOD - 1), T[j][i] = -T[i][j];
    }
    rep(i, 0, n) rep(j, 0, k) if (!rnd(0, d))
      h.addEdge(i, j), E[i][j] = rnd(1, MOD - 1);
    CHECK(rk(T) == 2 * b.solve());
    CHECK(rk(E) == h.run());
  }
}
