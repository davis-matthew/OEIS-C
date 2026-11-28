/*
 * A328363  Partial sums of A057640.
 * https://oeis.org/A328363
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A057640(k), A057640(k) = floor(H(k) +
 *            exp(H(k))*log(H(k))), H(k) = Sum_{j=1..k} 1/j
 * Range:     u8 n <= 14, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    long double H = 0.0L;
    const long double eps = 1e-12L;
    for (idx_t k = 1; k <= n; ++k) {
        H += 1.0L / (long double)k;
        long double val = H + expl(H) * logl(H);
        unsigned long long t = (unsigned long long)floorl(val + eps);
        sum += (seq_t)t;
    }
    return sum;
}
