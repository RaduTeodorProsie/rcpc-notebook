// Every claim of snippets/library/*.typ that can be checked.
#include "testlib.h"
static ostringstream out;
#define cout out
void pr(__int128 x) { if (x > 9) pr(x / 10); cout << int(x % 10); }
#undef cout
int main() {
  {  // algorithms
    vi v{5, 1, 4, 1, 3};
    auto b = v.begin(), e = v.end();
    nth_element(b, b + 2, e);
    CHECK(v[2] == 3 && max(v[0], v[1]) <= 3 && min(v[3], v[4]) >= 3);
    sort(b, e); v.erase(unique(b, e), e);
    CHECK((v == vi{1, 3, 4, 5}));
    b = v.begin(), e = v.end();
    CHECK(lower_bound(b, e, 3) - b == 1 && upper_bound(b, e, 3) - b == 2);
    CHECK(partition_point(b, e, [](int x) { return x < 4; }) - b == 2);
    rotate(b, b + 1, e);
    CHECK((v == vi{3, 4, 5, 1}));
    auto m = stable_partition(b, e, [](int x) { return x % 2 == 1; });
    CHECK((v == vi{3, 5, 1, 4}) && m - b == 3);
    vi w{1, 4, 2, 3};
    inplace_merge(w.begin(), w.begin() + 2, w.end());
    CHECK((w == vi{1, 2, 3, 4}));
    vi p{1, 1, 2};
    int cnt = 1;
    while (next_permutation(all(p))) ++cnt;
    CHECK(cnt == 3 && is_sorted(all(p)));
    vi x{1, 2, 2, 5}, y{2, 5}, c;
    merge(all(x), all(y), back_inserter(c));
    CHECK((c == vi{1, 2, 2, 2, 5, 5})); c.clear();
    set_union(all(x), all(y), back_inserter(c));
    CHECK((c == vi{1, 2, 2, 5})); c.clear();
    set_intersection(all(x), all(y), back_inserter(c));
    CHECK((c == vi{2, 5})); c.clear();
    set_difference(all(x), all(y), back_inserter(c));
    CHECK((c == vi{1, 2}));
    CHECK(includes(all(x), all(y)) && !includes(all(y), all(x)));
    vi big{2000000000, 2000000000};
    CHECK(accumulate(all(big), 0LL) == 4000000000LL);
    partial_sum(all(x), x.begin());
    CHECK((x == vi{1, 3, 5, 10}));
    vi mx{1, 7, 7};
    CHECK(max_element(all(mx)) - mx.begin() == 1);
  }
  {  // containers
    list<int> l{1, 2}, m{7, 8, 9};
    auto it = m.begin();
    l.splice(next(l.begin()), m, it);
    CHECK((l == list<int>{1, 7, 2}) && *it == 7 && *next(it) == 2);
    l.splice(l.end(), m, m.begin(), m.end());
    CHECK((l == list<int>{1, 7, 2, 8, 9}) && m.empty());
    m = {0}, l.splice(l.begin(), m);
    CHECK(l.front() == 0 && sz(l) == 6);
    set<int> a{1, 2}, b{2, 3};
    a.merge(b);
    CHECK((a == set<int>{1, 2, 3}) && (b == set<int>{2}));
    map<int, int> mp{{1, 10}};
    auto h = mp.extract(1); h.key() = 5; mp.insert(move(h));
    CHECK(mp.count(5) && !mp.count(1) && mp[5] == 10);
    for (auto i = a.begin(); i != a.end();)
      if (*i % 2) i = a.erase(i);
      else ++i;
    CHECK((a == set<int>{2}));
    vi v{1, 2, 3};
    erase_if(v, [](int x) { return x == 2; });
    CHECK((v == vi{1, 3}));
    multiset<int> ms{4, 4, 4};
    ms.erase(ms.find(4));
    CHECK(sz(ms) == 2); ms.erase(4);
    CHECK(ms.empty());
    priority_queue<int, vector<int>, greater<>> q;
    q.push(3), q.push(1);
    CHECK(q.top() == 1);
    auto cmp = [](int x, int y) { return x % 10 < y % 10; };
    priority_queue<int, vector<int>, decltype(cmp)> r(cmp);
    r.push(19), r.push(52);
    CHECK(r.top() == 19);
    v.resize(3, 9);
    CHECK((v == vi{1, 3, 9})); v.assign(2, 0);
    CHECK((v == vi{0, 0}));
  }
  {  // numbers
    CHECK(llround(2.5) == 3 && llround(-2.5) == -3);
    CHECK(-7 / 2 == -3 && -7 % 2 == -1);
    rep(x, -20, 21) rep(y, 1, 8) {
      CHECK(x / y - (x % y < 0) == (int)floor(1.0 * x / y));
      CHECK(x / y + (x % y > 0) == (int)ceil(1.0 * x / y));
    }
    for (ll k : {1LL, 94906267LL, 3037000498LL, 3037000499LL}) for (ll n : {k * k - 1, k * k}) {
      ll r = sqrtl(n);
      while (r * r > n) --r;
      while (r + 1 <= n / (r + 1)) ++r;
      CHECK(r == (n == k * k ? k : k - 1));
    }
    for (ll n : {0LL, LLONG_MAX}) {
      ll r = sqrtl(n);
      while (r * r > n) --r;
      while (r + 1 <= n / (r + 1)) ++r;
      CHECK(r == (n ? 3037000499LL : 0));
    }
    double pi = acos(-1);
    CHECK(atan2(1, 0) > 1.57 && hypot(3, 4) == 5);
    CHECK(fabs(remainder(1.5 * pi, 2 * pi) + pi / 2) < 1e-12);
    CHECK(gcd(-4, 6LL) == 2 && lcm(-4, 6) == 12);
    ll r;
    CHECK(__builtin_mul_overflow(1LL << 40, 1LL << 40, &r));
    CHECK(!__builtin_mul_overflow(3LL, 4LL, &r) && r == 12);
    pr((__int128)1000000000000000000LL * 1000 + 7);
    CHECK(out.str() == "1000000000000000000007");
  }
  {  // strings, input, bits
    istringstream in("3\n\n  a b\n");
    int n;
    string s, t;
    in >> n >> ws, getline(in, s);
    CHECK(n == 3 && s == "a b");
    stringstream ss(s);
    int k = 0;
    while (ss >> t) ++k;
    CHECK(k == 2);
    s = "abcabc";
    CHECK(s.substr(1, 2) == "bc" && s.find("bc", 2) == 4);
    CHECK(s.find("x") == string::npos);
    CHECK(stoll("101", 0, 2) == 5 && to_string(-12) == "-12");
    CHECK(popcount(7u) == 3 && bit_width(8u) == 4);
    CHECK(bit_ceil(9u) == 16 && countr_zero(8u) == 3);
    bitset<9> bs(0b10100);
    CHECK(bs._Find_first() == 2 && bs._Find_next(2) == 4);
    CHECK(bs._Find_next(4) == 9);
  }
}
