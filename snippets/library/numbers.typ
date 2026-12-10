// Name: Numbers, strings, bits
#import "/snippets/sheet.typ": lib
#lib(
  [`llround(x)`], [nearest `ll`, halves away from $0$. `round`, `floor`, `ceil`, `pow` return a double],
  [`x / y`, `x % y`], [round towards $0$: `-7 / 2 == -3`, `-7 % 2 == -1`. \ For $y > 0$: floor `x / y - (x % y < 0)`, \ ceil `x / y + (x % y > 0)`],
  [`ll r = sqrtl(n)`], [then `while (r * r > n) --r;` and \ `while (r + 1 <= n / (r + 1)) ++r;`],
  [`atan2(y, x)`], [$y$ first; in $[-pi, pi]$. `hypot(x, y)`: length. $pi$ = `acos(-1)`. `remainder(a, 2 * pi)`: angle to $[-pi, pi]$],
  [`gcd(a, b)`, `lcm`], [never negative. `min`, `max` need equal types],
  [`__builtin_mul_overflow`], [`(a, b, &r)`: `r = a * b`, true if it overflowed],
  [`cout << fixed`], [`<< setprecision(10) << x`],
  [`__int128`], [no `cin`/`cout`. Print $x >= 0$: `void pr(__int128 x)` \ `{ if (x > 9) pr(x / 10);` \ `cout << int(x % 10); }`],
  [`getline(cin, s)`], [after `cin >> n` first `cin >> ws` (skips all white space, also empty lines)],
  [`stringstream ss(s)`], [split a line: `while (ss >> x)`],
  [`s.substr(i, len)`], [length, not end. `s.find(t, from)`: index or `string::npos`],
  [`stoll(s)`, `to_string(x)`], [`stoll(s, 0, 2)`: read in base 2],
  [`popcount(x)`], [C++20, unsigned only. `bit_width`, `countr_zero`],
  [`bs._Find_first()`], [bitset; `_Find_next(i)`: next 1 after `i`, the size if none],
)
