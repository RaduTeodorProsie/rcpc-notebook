/**
 * Name: Aho-Corasick
 * Description: Automaton over nonempty lowercase patterns.
 *   `add` returns the end node; `ends[i]` is that of pattern $i$
 *   (equal patterns share it). After `build`: `nx` is the full
 *   transition table, `link[v]` the longest proper suffix of $v$
 *   in the trie, `finale[v]` the nearest pattern end strictly up
 *   the link chain ($0$ if none), `term[v]` the number of
 *   patterns ending exactly at $v$, `cnt[v]` the number ending
 *   in state $v$, and `ord` the BFS order (`ord[0] = 0`;
 *   reverse it to push values along links).
 *   Patterns ending in state $v$: $v$ if `term[v]`, then
 *   `for (u = finale[v]; u; u = finale[u])`. For texts
 *   avoiding all patterns, forbid states with `cnt > 0`.
 * Time: $O(26 dot sum |p_i|)$
 */
#pragma once
struct Aho {
  vector<array<int, 26>> nx{{}}; //!
  vi link, finale, cnt, term, ord{0}, ends;
  int add(const string& s) {
    int v = 0;
    for (char ch : s) {
      int c = ch - 'a'; //!
      if (!nx[v][c]) nx[v][c] = sz(nx), nx.emplace_back();
      v = nx[v][c];
    }
    ends.push_back(v);
    return v;
  }
  void build() { // 0 = no child: the root is no one's child
    link = finale = cnt = term = vi(sz(nx));
    for (int e : ends) term[e]++;
    rep(i, 0, sz(ord)) { // ord grows: it is the BFS queue
      int v = ord[i];
      rep(c, 0, 26) { //!
        int l = v ? nx[link[v]][c] : 0, &u = nx[v][c];
        if (!u) u = l;
        else {
          link[u] = l, cnt[u] = term[u] + cnt[l];
          finale[u] = term[l] ? l : finale[l];
          ord.push_back(u);
        }
      }
    }
  }
};
// --- uses ---
ll totalMatches(Aho& a, const string& t) {
  ll r = 0;
  int v = 0;
  for (char c : t) v = a.nx[v][c - 'a'], r += a.cnt[v]; //!
  return r;
}
// h[a.ends[i]] = number of occurrences of pattern i in t.
vector<ll> hits(Aho& a, const string& t) {
  vector<ll> h(sz(a.nx));
  int v = 0;
  for (char c : t) v = a.nx[v][c - 'a'], h[v]++; //!
  for (int i = sz(a.ord) - 1; i > 0; --i)
    h[a.link[a.ord[i]]] += h[a.ord[i]];
  return h;
}
