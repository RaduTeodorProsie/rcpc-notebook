// Name: Containers
#import "/snippets/sheet.typ": lib
#lib(
  [`l.splice(it, m)`], [lists: moves all of `m` before `it`, $O(1)$. `(it, m, i)`: only element `i`. `(it, m, i, j)`: $[i, j)$, $O(1)$ if `m` is `l`, else linear. Iterators stay valid],
  [`a.merge(b)`], [set/map: moves the keys `a` lacks out of `b`, without copying; the others stay in `b`],
  [`m.extract(k)`], [rename a key: `auto h = m.extract(k); h.key() = k2; m.insert(move(h));` (`k` in `m`, `k2` not)],
  [`it = s.erase(it)`], [erase inside a loop (else `++it`). C++20: `erase_if(s, f)`, also for vectors],
  [`ms.erase(ms.find(x))`], [one copy; `ms.erase(x)` erases all of them],
  [`m.count(k)`], [`m[k]` inserts `k` if it is missing],
  [`priority_queue`], [min on top: `priority_queue<T, vector<T>, greater<>>`. Own order, lambda `cmp`: `<T, vector<T>, decltype(cmp)> q(cmp)`; the top is the _last_ in `cmp` order],
  [`v.resize(n, x)`], [sets only the new elements; `v.assign(n, x)` sets all],
)
