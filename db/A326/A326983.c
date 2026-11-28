/*
 * A326983  Coefficients in asymptotic expansion of sequence A309618.
 * https://oeis.org/A326983
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=1, a(1)=0, a(n) = Sum_{k=1..floor(n/2)}
 *            k!*2^k*Stirling2(n-1,2k-1) for n>=2 (coefficient of 1/n^j in
 *            Sum_k k!*2^k/(n(n-1)...(n-2k+1)))
 * Range:     u8 n <= 6, u16 n <= 8, u32 n <= 14, u64 n <= 22, u128 n <= 37,
 *            big any n
 * Validated: full, pass, 115 terms through n = 114 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (n == 1) return 0;

    idx_t m = n - 1;
    seq_t *S = mem_new(seq_t, (size_t)(m + 2));
    if (!S) return 0;

    /* S[r] = Stirling2(i, r), rows built in place */
    S[0] = 1;
    for (idx_t i = 1; i <= m; ++i)
    {
        for (idx_t r = i; r >= 1; --r)
            S[r] = (seq_t)r * S[r] + S[r - 1];
        S[0] = 0;
    }

    seq_t sum = 0;
    seq_t f = 1; /* k! * 2^k */
    idx_t kmax = n / 2;
    for (idx_t k = 1; k <= kmax; ++k)
    {
        f *= (seq_t)(2 * k);
        sum += f * S[2 * k - 1];
    }

    mem_free(S);
    return sum;
}
