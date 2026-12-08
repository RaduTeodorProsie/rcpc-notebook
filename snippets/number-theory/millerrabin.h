/**
 * Name: Miller-Rabin
 * Description: *Needs `__int128`* (64-bit products in `mulm`).
 *   Deterministic primality test for all 64-bit
 *   integers. `powm` is modular power for any modulus.
 * Time: $7$ modular exponentiations
 */
#pragma once
using ull = unsigned long long;
ull mulm(ull a, ull b, ull m) {
  return (__uint128_t)a * b % m;
}
ull powm(ull b, ull e, ull m) {
  ull r = 1 % m;
  for (b %= m; e; e >>= 1, b = mulm(b, b, m))
    if (e & 1) r = mulm(r, b, m);
  return r;
}
bool isPrime(ull n) {
  if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
  ull s = __builtin_ctzll(n - 1), d = n >> s;
  for (ull a : {2, 325, 9375, 28178, 450775, 9780504,
                1795265022}) {
    ull p = powm(a % n, d, n), i = s;
    while (p != 1 && p != n - 1 && a % n && i--)
      p = mulm(p, p, n);
    if (p != n - 1 && i != s) return false;
  }
  return true;
}
