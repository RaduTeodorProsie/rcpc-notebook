#include "strings/aho.h"
#include "testlib.h"
// Stress against brute force. Seed s reseeds the generator, so a failure
// prints a seed that reproduces it alone: ./aho FIRST_SEED NUM_SEEDS.
const int INF = 1e9;

vector<string> genPatterns(int sig) {
  char hi = char('a' + sig - 1);
  vector<string> p;
  int k = rnd(1, 6);
  while (sz(p) < k) {
    int kind = sz(p) ? rnd(0, 4) : 0;
    const string& o = sz(p) ? p[rnd(0, sz(p) - 1)] : "";
    int l = rnd(1, sz(o) ? sz(o) : 1);
    if (kind == 0) p.push_back(rstr(rnd(1, 5), 'a', hi));
    else if (kind == 1) p.push_back(o);                       // duplicate
    else if (kind == 2) p.push_back(o.substr(0, l));          // prefix
    else if (kind == 3) p.push_back(o.substr(sz(o) - l));     // suffix
    else if (sz(o) < 5) p.push_back(o + rstr(rnd(1, 5 - sz(o)), 'a', hi));  // extension
  }
  shuffle(all(p), trng);
  return p;
}

bool endsWith(const string& t, int i, const string& p) {  // t[0, i) ends with p
  return sz(p) <= i && t.compare(i - sz(p), sz(p), p) == 0;
}

void one(int seed) {
  trng.seed(seed);
  int sig = rnd(2, 3), k;
  char hi = char('a' + sig - 1);
  vector<string> pat = genPatterns(sig);
  k = sz(pat);
  Aho a;
  rep(i, 0, k) CHECK(a.add(pat[i]) == a.ends[i], "seed %d", seed);
  a.build();
  int n = sz(a.nx);

  // --- structure vs brute force on the node strings ---
  map<string, int> node;  // trie strings -> node, found by walking nx
  for (auto& p : pat) rep(l, 0, sz(p) + 1) {
    int v = 0;
    rep(j, 0, l) v = a.nx[v][p[j] - 'a'];
    string s = p.substr(0, l);
    CHECK(!node.count(s) || node[s] == v, "seed %d: two nodes for %s", seed, s.c_str());
    node[s] = v;
  }
  CHECK(sz(node) == n, "seed %d: %d nodes, %d trie strings", seed, n, sz(node));
  vector<string> str(n);
  for (auto& [s, v] : node) str[v] = s;
  CHECK(str[0] == "", "seed %d", seed);
  auto isEnd = [&](const string& s) { return count(all(pat), s) > 0; };
  rep(i, 0, k) rep(j, 0, k) CHECK((a.ends[i] == a.ends[j]) == (pat[i] == pat[j]), "seed %d", seed);
  rep(v, 0, n) {
    const string& s = str[v];
    CHECK(a.term[v] == count(all(pat), s), "seed %d: term[%d]", seed, v);
    int c = 0;
    for (auto& p : pat) c += endsWith(s, sz(s), p);
    CHECK(a.cnt[v] == c, "seed %d: cnt[%d]", seed, v);
    if (!v) continue;
    int lk = -1, fin = 0;  // longest proper suffix in the trie / that is a pattern
    rep(l, 1, sz(s) + 1) {
      string suf = s.substr(l);
      if (lk < 0 && node.count(suf)) lk = node[suf];
      if (!fin && suf != "" && isEnd(suf)) fin = node[suf];
    }
    CHECK(a.link[v] == lk && lk != v, "seed %d: link[%s]", seed, s.c_str());
    if (sz(s) == 1) CHECK(a.link[v] == 0, "seed %d", seed);
    CHECK(a.finale[v] == fin, "seed %d: finale[%s]", seed, s.c_str());
    CHECK(a.finale[v] == (a.term[a.link[v]] ? a.link[v] : a.finale[a.link[v]]), "seed %d", seed);
  }
  rep(v, 0, n) rep(c, 0, sig) {  // nx[v][c] = longest suffix of str[v]+c in the trie
    string s = str[v] + char('a' + c);
    int e = 0;
    rep(l, 0, sz(s) + 1) if (node.count(s.substr(l))) { e = node[s.substr(l)]; break; }
    CHECK(a.nx[v][c] == e, "seed %d: nx[%s][%c]", seed, str[v].c_str(), 'a' + c);
  }
  CHECK(sz(a.ord) == n && a.ord[0] == 0, "seed %d", seed);
  vi seen(n);
  rep(i, 0, n) {
    seen[a.ord[i]]++;
    if (i) CHECK(sz(str[a.ord[i - 1]]) <= sz(str[a.ord[i]]), "seed %d: ord not BFS", seed);
  }
  CHECK(count(all(seen), 1) == n, "seed %d: ord not a permutation", seed);

  // --- text queries ---
  string t = rstr(rnd(0, 30), 'a', hi);
  int m = sz(t);
  vector<ll> h = hits(a, t);
  ll total = 0;
  rep(i, 0, k) {  // per-pattern counts (reverse-BFS propagation)
    ll c = 0;
    rep(j, 1, m + 1) c += endsWith(t, j, pat[i]);
    total += c;
    CHECK(h[a.ends[i]] == c, "seed %d: hits of pattern %d", seed, i);
  }
  CHECK(totalMatches(a, t) == total, "seed %d", seed);

  vi len(n);  // pattern length of each end node
  rep(i, 0, k) len[a.ends[i]] = sz(pat[i]);
  vi dp(m + 1, INF), nd(m + 1, INF);  // fewest patterns that t[0, i) splits into
  dp[0] = nd[0] = 0;
  int v = 0;
  rep(i, 1, m + 1) {
    v = a.nx[v][t[i - 1] - 'a'];
    set<int> want;  // nodes of the patterns ending at position i
    int c = 0;
    rep(j, 0, k) if (endsWith(t, i, pat[j])) {
      want.insert(a.ends[j]), c++;
      if (nd[i - sz(pat[j])] < INF) nd[i] = min(nd[i], nd[i - sz(pat[j])] + 1);
    }
    CHECK(a.cnt[v] == c, "seed %d: cnt at position %d", seed, i);
    vi got;
    if (a.term[v]) got.push_back(v);
    for (int u = a.finale[v]; u; u = a.finale[u]) got.push_back(u);
    for (int u : got) {
      CHECK(a.term[u] > 0, "seed %d", seed);
      if (dp[i - len[u]] < INF) dp[i] = min(dp[i], dp[i - len[u]] + 1);
    }
    CHECK(set<int>(all(got)) == want && sz(got) == sz(want), "seed %d: matches at %d", seed, i);
    CHECK(dp[i] == nd[i], "seed %d: split dp at %d", seed, i);
  }

  // --- strings of length L <= 8 avoiding every pattern ---
  const int L = 8;
  vector<ll> f(n), viaDp(L + 1), brute(L + 1);
  f[0] = 1;
  rep(l, 0, L + 1) {
    for (ll x : f) viaDp[l] += x;
    vector<ll> g(n);
    rep(u, 0, n) if (f[u]) rep(c, 0, sig) {
      int w = a.nx[u][c];
      if (!a.cnt[w]) g[w] += f[u];
    }
    f = g;
  }
  string s;  // brute: DFS over avoiding strings (avoiding is prefix-closed)
  auto dfs = [&](auto& self) -> void {
    brute[sz(s)]++;
    if (sz(s) == L) return;
    rep(c, 0, sig) {
      s += char('a' + c);
      bool ok = true;
      for (auto& p : pat) ok &= !endsWith(s, sz(s), p);
      if (ok) self(self);
      s.pop_back();
    }
  };
  dfs(dfs);
  rep(l, 0, L + 1) CHECK(viaDp[l] == brute[l], "seed %d: avoiding, L = %d", seed, l);
}

int main(int argc, char** argv) {
  int first = argc > 1 ? atoi(argv[1]) : 1, num = argc > 2 ? atoi(argv[2]) : 5000;
  rep(seed, first, first + num) one(seed);
  printf("aho: %d seeds ok\n", num);
}
