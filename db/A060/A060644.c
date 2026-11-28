/*
 * A060644  a(n) = floor((n+1)^(n+1)/n^n).
 * https://oeis.org/A060644
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor((n+1)^(n+1)/n^n) = floor((n+1) e exp(v)), v = n
 *            log(1+1/n) - 1 summed as a series, in long double; exact integer
 *            division for n <= 20. (It is not floor(e (n+1/2)): the value is e
 *            (n + 1/2 - 1/(24n) + ...).)
 * Range:     u8 n <= 93, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    const long double E = 2.718281828459045235360287471352662498L;
    uint64_t N = (uint64_t)n;
    long double x, t, s = 0.0L;
    int j;
    if (N == 0) return (seq_t)1;
    if (N <= 20) {                          /* (n+1)^(n+1) < 2^128 */
        unsigned __int128 p = 1, q = 1;
        uint64_t i;
        for (i = 0; i <= N; i++) p *= (N + 1);
        for (i = 0; i < N; i++) q *= N;
        return (seq_t)(uint64_t)(p / q);
    }
    x = 1.0L / (long double)N; t = -x;
    for (j = 1; j < 200; j++) {             /* v = -x/2 + x^2/3 - ... */
        long double term = t / (long double)(j + 1);
        s += term;
        if (fabsl(term) < 1e-40L) break;
        t *= -x;
    }
    return (seq_t)(uint64_t)floorl((long double)(N + 1) * E * expl(s));
}
