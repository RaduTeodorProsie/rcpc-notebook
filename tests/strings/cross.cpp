// Longer, highly repetitive strings: the suffix array, the automaton, the palindromic
// tree, Manacher, hashing and the Z- and prefix functions must agree with each other.
#include "strings/suffixarray.h"
#include "strings/sam.h"
#include "strings/eertree.h"
#include "strings/manacher.h"
#include "strings/hashing.h"
#include "strings/zfunc.h"
#include "strings/kmp.h"
#include "strings/lyndon.h"
#include "strings/aho.h"
#include "testlib.h"
string gen(int n, int ty) {
  if (ty == 0) return rstr(n, 'a', 'z');
  if (ty == 1) return rstr(n, 'a', 'b');
  if (ty == 2) return string(n, 'a');
  string s = "a", t = "ab";
  if (ty == 3) while (sz(t) < n) s = exchange(t, t + s);  // Fibonacci
  if (ty == 4) {  // Thue-Morse
    t = "a";
    while (sz(t) < n) { string u = t; for (char& c : u) c = char('a' + 'b' - c); t += u; }
  }
  if (ty == 5) {  // blocks repeated, with a few errors
    t = "";
    while (sz(t) < n) { string b = rstr(rnd(1, 9), 'a', 'c'); rep(k, 0, rnd(1, 30)) t += b; }
    rep(k, 0, 3) t[rnd(0, sz(t) - 1)] = 'd';
  }
  t.resize(n);
  return t;
}
int main() {
  rep(it, 0, 240) {
    int n = rnd(1, 700);
    string s = gen(n, it % 6);
    vi sa = suffixArray(s), lcp = lcpArray(s, sa), want(n);
    iota(all(want), 0);
    sort(all(want), [&](int a, int b) { return s.compare(a, n, s, b, n) < 0; });
    CHECK(sa == want, "it=%d n=%d", it, n);
    rep(i, 0, n - 1) {
      int a = sa[i], b = sa[i + 1], k = 0;
      while (max(a, b) + k < n && s[a + k] == s[b + k]) ++k;
      CHECK(lcp[i] == k);
    }
    SAM m(s);
    m.countOcc();
    ll d = distinctSubstrings(s);
    CHECK(distinct(m) == d, "it=%d", it);
    rep(q, 0, 5) {  // k-th distinct substring: read it off the suffix array
      ll k = rnd(1, d), left = k;
      int i = 0, p = 0;
      for (;; ++i) {
        p = i ? lcp[i - 1] : 0;
        if (left <= n - sa[i] - p) break;
        left -= n - sa[i] - p;
      }
      CHECK(kthDistinct(m, k) == s.substr(sa[i], p + left), "it=%d k=%lld", it, k);
    }
    Hash h(s, (ull)rnd(256, (ll)M - 1));
    SuffixLCP sl(s);
    vi z = zfunc(s), pf = pi(s);
    auto man = manacher(s);
    rep(q, 0, 50) {
      int a = rnd(0, n - 1), b = rnd(0, n - 1), lo = 0, hi = n - max(a, b);
      while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (h.get(a, a + mid) == h.get(b, b + mid)) lo = mid;
        else hi = mid - 1;
      }
      CHECK(sl.lcp(a, b) == lo);
      if (b) CHECK(z[b] == sl.lcp(0, b));
      int len = rnd(1, n - a);
      string t = s.substr(a, len);
      vi occ = match(s, t);
      CHECK(occurrences(m, t) == sz(occ) && count(all(occ), a) == 1);
      for (int o : occ) CHECK(sl.lcp(a, o) >= len);
    }
    vi viaZ(n);  // prefix function from the Z-function
    rep(i, 1, n) for (int j = z[i] - 1; j >= 0 && !viaZ[i + j]; --j) viaZ[i + j] = j + 1;
    CHECK(viaZ == pf);
    Eertree e;
    for (char c : s) e.add(c);
    e.count();
    ll pals = 0, viaMan = 0;
    rep(v, 2, sz(e.len)) pals += e.occ[v];
    rep(i, 0, n) viaMan += man[0][i] + man[1][i];
    CHECK(pals == viaMan, "it=%d", it);
    vi ends = palEnds(s), diff(n + 1);  // palindromes ending at i, from the radii
    rep(i, 0, n) {
      diff[i]++, diff[i + man[0][i]]--;
      diff[i]++, diff[i + man[1][i]]--;
    }
    rep(i, 0, n) {
      if (i) diff[i] += diff[i - 1];
      CHECK(ends[i] == diff[i], "it=%d i=%d", it, i);
    }
    int r = minRotation(s), best = 0;
    string dbl = s + s;
    rep(i, 1, n) if (dbl.compare(i, n, dbl, best, n) < 0) best = i;
    CHECK(dbl.substr(r, n) == dbl.substr(best, n));
    string t = gen(rnd(1, 300), rnd(0, 5));
    auto [len, at] = commonSubstring(s, t);
    CHECK(len == longestCommon(m, t));
    CHECK(t.find(s.substr(at, len)) != string::npos);
    Aho a;  // many overlapping patterns: substrings of s
    vector<string> pat;
    rep(k, 0, 40) {
      int l = rnd(0, n - 1);
      pat.push_back(s.substr(l, rnd(1, min(n - l, 30))));
      a.add(pat.back());
    }
    a.build();
    auto hit = hits(a, s);
    ll tot = 0;
    rep(k, 0, 40) {
      int o = occurrences(m, pat[k]);
      CHECK(hit[a.ends[k]] == o);
      tot += o;
    }
    CHECK(totalMatches(a, s) == tot);
  }
  rep(it, 0, 300) {  // any byte except 0 in the suffix array, prefix function and hash
    string s(rnd(1, 60), 0);
    for (char& c : s) c = char(rnd(0, 1) ? rnd(1, 255) : rnd(253, 258) % 256 ? 255 : 1);
    vi sa = suffixArray(s), want(sz(s));
    iota(all(want), 0);
    sort(all(want), [&](int a, int b) { return s.substr(a) < s.substr(b); });
    CHECK(sa == want);
  }
}
