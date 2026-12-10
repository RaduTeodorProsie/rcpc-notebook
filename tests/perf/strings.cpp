// Performance: the linear string algorithms on inputs where a lost bound makes them quadratic.
#include "strings/zfunc.h"
#include "strings/manacher.h"
#include "strings/kmp.h"
#include "strings/lyndon.h"
#include "strings/suffixarray.h"
#include "strings/sam.h"
#include "testlib.h"
int main() {
  const int n = 1000000;
  string a(n, 'a'), ab, per;
  rep(i, 0, n / 2) ab += "ab";
  string blk = rstr(1000, 'a', 'b');
  while (sz(per) < n) per += blk;
  ll check = 0;
  for (auto& s : {a, ab, per}) {
    PERF("z, prefix function, Manacher, Lyndon 1e6", 100) {
      auto m = manacher(s);
      check += zfunc(s)[1000] + pi(s).back() + m[0][n / 2] + m[1][n / 2] + sz(duval(s)) + minRotation(s);
    }
    PERF("suffix array and LCP 1e6", 2000) {
      vi sa = suffixArray(s);
      check += lcpArray(s, sa)[n / 2];
    }
    PERF("suffix automaton 1e6, occurrences", 800) {
      SAM t(s);
      t.countOcc();
      check += distinct(t);
    }
  }
  printf("checksum %lld\n", check);
}
