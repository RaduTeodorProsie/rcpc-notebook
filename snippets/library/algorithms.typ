// Name: Algorithms
#import "/snippets/sheet.typ": lib
`b = v.begin()`, `e = v.end()`; `b, e` can be `all(v)`.
#v(1.5pt)
#lib(
  [`lower_bound(b, e, x)`], [first $>= x$; `upper_bound`: first $> x$. On a set use `s.lower_bound(x)`: the free one is $O(n)$],
  [`partition_point(b, e, f)`], [first with `f` false (`f`: true, then false)],
  [`nth_element(b, b+k, e)`], [$O(n)$: `v[k]` as if sorted, none larger before it, none smaller after],
  [`unique(b, e)`], [drops equal neighbours: `sort(b, e); v.erase(unique(b, e), e);`],
  [`rotate(b, b+k, e)`], [`v[k]` becomes first (left shift by `k`)],
  [`next_permutation(b, e)`], [start sorted; false after the last one. Equal elements: each arrangement once],
  [`stable_partition(b, e, f)`], [`f` true first, order kept; returns the border],
  [`inplace_merge(b, m, e)`], [merges sorted $[b, m)$ and $[m, e)$],
  [`merge`, `set_union`, \ `set_intersection`, \ `set_difference`], [sorted inputs: `merge(all(a), all(b), back_inserter(c))`; all four are called like this],
  [`includes(all(a), all(b))`], [is sorted `b` a sub(multi)set of sorted `a`?],
  [`accumulate(b, e, 0LL)`], [sum; with `0` it is added up in `int`],
  [`partial_sum(b, e, out)`], [prefix sums, in the element type of `v`],
  [`max_element(b, e)`], [iterator to the first maximum; index: `- b`],
  [`iota(b, e, 0)`], [$0, 1, 2, dots$; then sort indices by `a[i] < a[j]`],
  [`sort(b, e, cmp)`], [`cmp` must be strict: `<=` can crash. `stable_sort` keeps the order of ties],
)
