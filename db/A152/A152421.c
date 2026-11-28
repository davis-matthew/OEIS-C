/*
 * A152421  a(n) = binomial(A000290(n), A006218(n)).
 * https://oeis.org/A152421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(n^2, Sum_{k=1..n} floor(n/k))
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 5, u64 n <= 8, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A152421_binom(uint64_t N, uint64_t K)
{
    if (K > N) return 0;
    if (K > N - K) K = N - K;
    seq_t r = 1;
    for (uint64_t i = 1; i <= K; i++) {
        r = r * (seq_t)(N - K + i) / (seq_t)i;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t d = 0;
    for (uint64_t k = 1; k <= m; k++) d += m / k;
    return A152421_binom(m * m, d);
}
