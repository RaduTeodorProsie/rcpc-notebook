/**
 * Name: Parallel binary search
 * Description: Events $0..T-1$ happen in order, and for each
 *   query $q$, `ok(q)` is false before some time and true after
 *   (false with no events applied).
 *   Returns for each query the number $p$ of events after which
 *   `ok` is still false, maximal ($p + 1$ events make it true;
 *   $p = T$: never). Every query climbs one bit per round, from
 *   the high bit down, like binary lifting: the events are
 *   replayed once from `reset()`, and each query is checked when
 *   its candidate $p + b$ is reached. `o` keeps the queries sorted
 *   by $p$: those that stay and those that move are both still
 *   sorted, so a merge replaces sorting. `reset`, `apply(i)` and
 *   `ok(q)` are the problem: pass lambdas.
 * Time: $O((T + Q) log T)$: each round $T$ `apply`, $Q$ `ok`
 */
#pragma once
template <class R, class A, class C>
vi parallelBS(int Q, int T, R reset, A apply, C ok) {
  vi p(Q), o(Q); // ok(q) is false after p[q] events
  iota(all(o), 0);
  for (int b = T ? 1 << __lg(T) : 0; b; b >>= 1) {
    vi stay, go;
    reset();
    int t = 0;
    for (int q : o) {
      int m = p[q] + b;
      while (m <= T && t < m) apply(t++);
      if (m > T || ok(q)) stay.push_back(q);
      else p[q] = m, go.push_back(q);
    }
    merge(all(stay), all(go), o.begin(),
          [&](int x, int y) { return p[x] < p[y]; });
  }
  return p;
}
