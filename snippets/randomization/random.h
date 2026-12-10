/**
 * Name: Random numbers
 * Description: `rng()` is a uniform 64-bit unsigned number (the same
 *   `rng` as in Pollard: keep one). `uid(l, r)`: integer in $[l, r]$,
 *   both ends included; `urd(l, r)`: real in $[l, r)$.
 *   `distinct(k, l, r)`: $k$ different integers of $[l, r]$, sorted,
 *   every set equally likely. Traps: pass `rng` by reference (a copy
 *   repeats the same numbers); `rng() % n` is fine, but
 *   `rng() % n - 5` is unsigned: cast to `ll` first; `rand()` may stop
 *   at 32767. While debugging use a fixed seed, `rng(5)`.
 * Time: `distinct` $O(k log k)$, the others $O(1)$
 * Usage: shuffle(all(v), rng);
 *   int x = v[rng() % sz(v)];
 *   bool b = bernoulli_distribution(0.3)(rng);
 *   double g = normal_distribution<>(mean, dev)(rng);
 *   // index i with probability w[i] / sum:
 *   discrete_distribution<int> D(all(w)); int i = D(rng);
 */
#pragma once
mt19937_64 rng(
    chrono::steady_clock::now().time_since_epoch().count());
ll uid(ll l, ll r) {
  return uniform_int_distribution<ll>(l, r)(rng);
}
double urd(double l, double r) {
  return uniform_real_distribution<double>(l, r)(rng);
}
vector<ll> distinct(int k, ll l, ll r) { // k <= r - l + 1
  set<ll> s;
  for (ll i = r - k + 1; i <= r; ++i)
    if (!s.insert(uid(l, i)).second) s.insert(i);
  return {all(s)};
}
