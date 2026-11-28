/*
 * A247785  Numbers k such that A247784(k+1) = A247784(k).
 * https://oeis.org/A247785
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th k with A247784(k+1) = A247784(k), A247784(k) =
 *            floor(1/(e - (1+1/k)^k)) = floor(-1/(e*expm1(v))), v =
 *            k*log(1+1/k) - 1 = sum_{j>=1} (-1)^j / ((j+1) k^j) summed
 *            directly (no cancellation), in long double (absolute error about
 *            1e-19*k); A247784 rises by 0 or 1 each step, so the count of such k
 *            in [1,K] is K - (A247784(K+1) - A247784(1)), and a(n) is found by
 *            binary search on it. The closed form floor((12k+11)/(6e)) is not
 *            exact (it drops the O(1/k) term; first wrong at k = 573)
 * Range:     u8 n <= 67, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

/* A247784(k) = floor(1/(e - (1+1/k)^k)) */
static uint64_t A247785_b(uint64_t k)
{
    const long double E = 2.718281828459045235360287471352662498L;
    long double v;
    if (k == 1) {
        v = logl(2.0L) - 1.0L;
    } else {
        /* v = k*log1p(1/k) - 1 = -x/2 + x^2/3 - x^3/4 + ..., x = 1/k <= 1/2 */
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

/* number of k in [1, K] with A247784(k+1) == A247784(k) */
static uint64_t A247785_count(uint64_t K)
{
    return K - (A247785_b(K + 1) - A247785_b(1));
}

seq_t a(idx_t n)
{
    uint64_t target = (uint64_t)n;
    uint64_t lo = 1, hi = 4 * target + 16;   /* the count grows like (1 - 2/e) K */
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if (A247785_count(mid) >= target) hi = mid;
        else lo = mid + 1;
    }
    return (seq_t)lo;
}
