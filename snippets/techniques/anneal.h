/**
 * Name: Simulated annealing
 * Description: Minimizes for `sec` seconds. `move()` makes a small random
 *   change, saves the solution if it is the best so far, and returns new
 *   $-$ old cost; `undo()` reverts it. `T0`: a typical change of the cost,
 *   `T1`: well below the smallest one. Pass lambdas.
 */
#pragma once
#include "randomization/random.h"
template <class M, class U> void anneal(double T0,
    double T1, double sec, M move, U undo) {
  auto now = chrono::steady_clock::now;
  auto st = now();
  double T = T0;
  for (unsigned it = 0;; ++it) {
    if (it % 64 == 0) { // reading the clock is slow
      chrono::duration<double> t = now() - st;
      if (t.count() >= sec) return;
      T = T0 * pow(T1 / T0, t.count() / sec);
    }
    double d = move();
    if (d > 0 && urd(0, 1) >= exp(-d / T)) undo();
  }
}
