/**
 * Name: Linear sieve
 * Description: For all $i <= n$: `lp[i]` the smallest prime factor, `phi`, `mu`;
 *  `pr` the primes. Factor $i$ by dividing by `lp[i]` until it is 1.
 * Time: $O(n)$
 */
#pragma once
vi lp, phi, mu, pr;
void sieve(int n) {
  lp.assign(n + 2, 0), phi = mu = lp, pr.clear();
  phi[1] = mu[1] = 1;
  rep(i, 2, n + 1) {
    if (!lp[i]) {
      lp[i] = i, phi[i] = i - 1, mu[i] = -1;
      pr.push_back(i);
    }
    for (int p : pr) {
      if (p > lp[i] || (ll)i * p > n) break;
      lp[i * p] = p;
      bool d = p == lp[i];
      phi[i * p] = phi[i] * (p - !d);
      mu[i * p] = d ? 0 : -mu[i];
    }
  }
}
