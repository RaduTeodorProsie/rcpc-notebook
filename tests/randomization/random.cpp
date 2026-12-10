#include "randomization/random.h"
#include "techniques/anneal.h"
#include "testlib.h"
int main() {
  rng.seed(5);
  map<ll, int> c;
  rep(i, 0, 70000) c[uid(-3, 3)]++;
  CHECK(sz(c) == 7 && c.begin()->first == -3);
  for (auto [x, k] : c) CHECK(abs(k - 10000) < 600);
  rep(i, 0, 10000) {
    double x = urd(2, 5);
    CHECK(2 <= x && x < 5);
  }
  map<vector<ll>, int> sets;  // every 3-subset of 6 equally likely
  rep(i, 0, 40000) sets[distinct(3, 10, 15)]++;
  CHECK(sz(sets) == 20);
  for (auto& [s, k] : sets) {
    CHECK(sz(s) == 3 && s[0] < s[1] && s[1] < s[2]);
    CHECK(s[0] >= 10 && s[2] <= 15 && abs(k - 2000) < 300);
  }
  CHECK(distinct(0, 1, 5).empty());
  CHECK((distinct(5, 1, 5) == vector<ll>{1, 2, 3, 4, 5}));
  {  // the Usage block
    vi v{1, 2, 3}, cnt(3);
    vector<double> w{1, 0, 3};
    shuffle(all(v), rng);
    int x = v[rng() % sz(v)];
    CHECK(1 <= x && x <= 3);
    int t = 0;
    double sum = 0;
    discrete_distribution<int> D(all(w));
    rep(i, 0, 40000) {
      t += bernoulli_distribution(0.3)(rng);
      sum += normal_distribution<>(7, 2)(rng);
      cnt[D(rng)]++;
    }
    CHECK(abs(t - 12000) < 600 && fabs(sum / 40000 - 7) < 0.1);
    CHECK(cnt[1] == 0 && abs(cnt[0] - 10000) < 600);
  }
  rep(it, 0, 5) {  // anneal: shortest tour of 8 points, vs brute force
    int n = 8;
    vector<pair<double, double>> p(n);
    for (auto& [x, y] : p) x = rndd(0, 100), y = rndd(0, 100);
    auto len = [&](const vi& o) {
      double s = 0;
      rep(i, 0, n) {
        auto [a, b] = p[o[i]];
        auto [c, d] = p[o[(i + 1) % n]];
        s += hypot(a - c, b - d);
      }
      return s;
    };
    vi o(n);
    iota(all(o), 0);
    double want = 1e18;
    vi q = o;
    do want = min(want, len(q));
    while (next_permutation(q.begin() + 1, q.end()));
    double cur = len(o), old = cur, best = cur;
    int l = 0, r = 0;
    anneal(50, 0.1, 0.2, [&] {
      l = (int)uid(0, n - 1), r = (int)uid(0, n - 1);
      if (l > r) swap(l, r);
      reverse(o.begin() + l, o.begin() + r + 1);
      old = cur, cur = len(o), best = min(best, cur);
      return cur - old;
    }, [&] { reverse(o.begin() + l, o.begin() + r + 1), cur = old; });
    CHECK(fabs(cur - len(o)) < 1e-9);
    CHECK(fabs(best - want) < 1e-9);
  }
}
