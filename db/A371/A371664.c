/*
 * A371664  a(n) is the number of arithmetic progressions that can be formed
 *          from all the interior angles (all integers when measured in
 *          degrees) of a regular polygon with A371663(n) sides.
 * https://oeis.org/A371664
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, full, nonn
 * Formula:   for the n-th term N of A371663, a(n) = number of integers d >= 0
 *            with a = (180(N-2) - d*N(N-1)/2)/N an integer, a >= 1 and a +
 *            (N-1)d <= 359 (search)
 * Range:     u8 n <= 27, u16 n <= 27, u32 n <= 27, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>

static long long A371664_count(long long N)
{
    long long S = 180 * (N - 2);
    long long C = N * (N - 1) / 2;
    long long maxd = 358 / (N - 1);
    long long cnt = 0;
    for (long long d = 0; d <= maxd; ++d) {
        long long num = S - d * C;
        if (num <= 0) break;
        if (num % N != 0) continue;
        long long a = num / N;
        if (a >= 1 && a + (N - 1) * d <= 359)
            ++cnt;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    idx_t seen = 0;
    for (long long N = 3; N <= 1000; ++N) {
        long long c = A371664_count(N);
        if (c > 0) {
            ++seen;
            if (seen == n)
                return (seq_t)c;
        }
    }
    return (seq_t)0;
}
