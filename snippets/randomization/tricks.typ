// Name: Randomized techniques
#set par(justify: true, spacing: 4.2pt)
#import "/snippets/sheet.typ": t
#t[Repeat][If one run succeeds with probability $p$, all of $k$ runs
fail with probability $(1-p)^k <= e^(-p k)$. For $p = 1/2$, $30$ runs
fail once in $10^9$. With many tests or queries, multiply the failure
probability by their number. Or repeat until the time is almost out.]

#t[Sample][If at least half of the elements are good (on the hidden
line, equal to the majority, ...), a random one is good with
probability $>= 1/2$ and a random pair with about $1/4$. Guess, check in
$O(n)$, repeat.]

#t[Random order][After a shuffle the prefix minimum changes only
$H_n approx ln n$ times on average. So to minimize $f(i)$ when testing
$f(i) < "best"$ is cheap and computing $f(i)$ needs a binary search:
shuffle, test each $i$, and search only if it passes: $n$ tests and
$O(log n)$ searches. (Reals: test $f(i) < "best" - epsilon$, or ties all
pass.)]

#t[XOR hashing][Give each value a random 64-bit number. Two sets are
equal iff the XORs of their numbers are (error $2^(-64)$). With prefix
XORs: every value occurs an even number of times in $[l, r)$ iff the
XOR there is $0$. _Equal multisets:_ compare sums (mod $2^64$) instead
of XORs; `chash()(v)` (`pbds.h`) saves storing the numbers.]

#t[Collisions][$n$ random values out of $N$ have about $n^2\/(2N)$ equal
pairs. $n = 10^6$: $500$ pairs for $N = 10^9$, but $2 dot 10^(-7)$ for
$N = 2^61$. So use 61- or 64-bit hashes when all pairs are compared.]

#t[Polynomials][A nonzero polynomial of degree $d$ is $0$ at a random
point mod $p$ with probability $<= d\/p$ (Schwartz–Zippel). So test
identities by plugging in random values, with $p = 2^61 - 1$ (`mul` in
`hashing.h`, on `rng() % M`) if $d$ or the number of tests is large. \
_$A B = C$ for matrices:_ compare $A(B r)$ and $C r$ for a random
vector $r$, $O(n^2)$ (Freivalds). Error $1\/p$ for $r$
random mod $p$, but $1\/2$ for a 0/1 vector. \
_Matching size:_ bipartite: the rank of the matrix with a random number
at each edge $(i, j)$ and $0$ elsewhere. Any graph: half the rank, with
$M_(i j) = x$, $M_(j i) = -x$ for each edge (Tutte). Use `gauss` on
`mint`, with a zero column added as $b$.]

#t[Colour coding][Is there a simple path on $k$ vertices? Colour the
vertices randomly with $k$ colours and look for a path with all colours
different: DP over (set of colours, last vertex), $O(2^k m)$. A fixed
path survives with probability $k!\/k^k > e^(-k)$, so do about $3 e^k$
runs.]
