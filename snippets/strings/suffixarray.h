/**
 * Name: Suffix array
 * Description: `sa` lists the suffixes of $s$ in sorted order.
 *   `lcp[i]` is the LCP of suffixes `sa[i]` and `sa[i+1]`.
 *   $s$ must not contain `'\0'`.
 * Time: $O(n log n)$
 */
#pragma once
vi suffixArray(const string& s) {
  int n = sz(s) + 1, a, b, lim = 256, p = 0;
  vi x(n), y(n), ws(max(n, lim)), sa(n);
  rep(i, 0, n - 1) x[i] = (unsigned char)s[i];
  iota(all(sa), 0);
  for (int j = 0; p < n; j = max(1, j * 2), lim = p) {
    p = j, iota(all(y), n - j);
    rep(i, 0, n) if (sa[i] >= j) y[p++] = sa[i] - j;
    fill(all(ws), 0);
    rep(i, 0, n) ws[x[i]]++;
    rep(i, 1, lim) ws[i] += ws[i - 1];
    for (int i = n; i--;) sa[--ws[x[y[i]]]] = y[i];
    swap(x, y), p = 1, x[sa[0]] = 0;
    rep(i, 1, n) a = sa[i - 1], b = sa[i], x[b] =
      (y[a] == y[b] && y[a + j] == y[b + j]) ? p - 1 : p++;
  }
  return {sa.begin() + 1, sa.end()};
}
vi lcpArray(const string& s, const vi& sa) {
  int n = sz(s), k = 0;
  vi rk(n), lcp(max(n - 1, 0));
  rep(i, 0, n) rk[sa[i]] = i;
  for (int i = 0; i < n; ++i, k -= !!k) {
    if (rk[i] == n - 1) { k = 0; continue; }
    for (int j = sa[rk[i] + 1]; s[i + k] == s[j + k];) ++k;
    lcp[rk[i]] = k;
  }
  return lcp;
}
// --- uses ---
// Number of distinct non-empty substrings.
ll distinctSubstrings(const string& s) {
  vi lcp = lcpArray(s, suffixArray(s));
  ll n = sz(s), r = n * (n + 1) / 2;
  for (int x : lcp) r -= x;
  return r;
}
// Longest common substring: (length, start in s). No '\1'.
pii commonSubstring(const string& s, const string& t) {
  string u = s + '\1' + t;
  vi sa = suffixArray(u), lcp = lcpArray(u, sa);
  int n = sz(s);
  pii best{0, 0};
  rep(i, 0, sz(lcp)) {
    int a = sa[i], b = sa[i + 1];
    if ((a < n) != (b < n))
      best = max(best, {lcp[i], a < n ? a : b});
  }
  return best;
}
#include "data-structures/sparsetable.h"
struct SuffixLCP { // LCP of suffixes i and j in O(1)
  int n;
  vi sa, rk;
  RMQ<int> rmq;
  SuffixLCP(const string& s) : n(sz(s)), sa(suffixArray(s)),
      rk(n), rmq(lcpArray(s, sa)) {
    rep(i, 0, n) rk[sa[i]] = i;
  }
  int lcp(int i, int j) {
    if (i == j) return n - i;
    int a = rk[i], b = rk[j];
    if (a > b) swap(a, b);
    return rmq.query(a, b);
  }
};
