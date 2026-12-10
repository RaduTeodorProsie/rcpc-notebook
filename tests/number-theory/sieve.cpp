#include "number-theory/sieve.h"
int main() {
  for (int n : {1, 2, 3, 10, 2000}) {
    sieve(n);
    int c = 0;
    rep(i, 1, n + 1) {
      int ph = 0, l = 0, m = 1, x = i;
      rep(j, 1, i + 1) ph += __gcd(i, j) == 1;
      for (int p = 2; p <= x; ++p) if (x % p == 0) {
        if (!l) l = p;
        x /= p, m = x % p ? -m : 0;
        while (x % p == 0) x /= p;
      }
      if (phi[i] != ph || mu[i] != m || lp[i] != l) return 1;
      if (l == i && i > 1) if (pr[c++] != i) return 1;
    }
    if (c != sz(pr)) return 1;
  }
}
