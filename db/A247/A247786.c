/*
 * A247786  Numbers k such that A247784(k+1) - A247784(k) = 1.
 * https://oeis.org/A247786
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k with A247784(k+1) - A247784(k) = 1; A247784 rises
 *            by 0 or 1 each step, so there are A247784(K+1) - A247784(1) such
 *            k <= K, and a(n) is found by binary search; A247784 is evaluated
 *            in long double from a series (no cancellation)
 * Range:     u8 n <= 188, u16 n <= 3000, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

/* A247784(k) = floor(1/(e - (1+1/k)^k)) = floor(-1/(e*expm1(v))), v =
   k*log(1+1/k) - 1 = sum_{j>=1} (-1)^j/((j+1) k^j), summed directly (no
   cancellation) in long double: absolute error about 1e-19*k. (The closed
   form floor((12k+11)/(6e)) drops the O(1/k) term and is wrong from k = 574.) */
static uint64_t A247784_b(uint64_t k)
{
    const long double E = 2.718281828459045235360287471352662498L;
    long double v;
    if (k == 1) {
        v = logl(2.0L) - 1.0L;
    } else {
        long double x = 1.0L / (long double)k, t = -x, s = 0.0L;
        int j;
        for (j = 1; j < 200; j++) {
            long double term = t / (long double)(j + 1);
            s += term;
            if (fabsl(term) < 1e-40L) break;
            t *= -x;
        }
        v = s;
    }
    return (uint64_t)floorl(-1.0L / (E * expm1l(v)));
}

seq_t a(idx_t n)
{
    uint64_t lo = 1, hi = 2 * (uint64_t)n + 16, b1 = A247784_b(1);  /* rises ~ 2/e per step */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A247784_b(mid + 1) - b1 >= (uint64_t)n) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
