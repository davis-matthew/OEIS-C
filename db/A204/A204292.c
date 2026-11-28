/*
 * A204292  a(n) = binomial(n, d(n)), where d(n) = A000005(n) is the number of
 *          divisors of n.
 * https://oeis.org/A204292
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(n, d(n)) where d(n) = divisor_count_u64(n)
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 47, u64 n <= 119,
 *            u128 n <= 359, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-22)
 * Helpers:   num_divisors
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/num_divisors.h"

seq_t a(idx_t n)
{
    /* The sequence is defined for n ≥ 1.  For n == 0 we return 0
       to avoid undefined behaviour in callers that might request
       a(0). */
    if (n == 0) return (seq_t)0;

    /* Compute the number of divisors of n */
    idx_t d = num_divisors(n);

    /* Ensure k = min(d, n - d) for the multiplicative
       binomial formula.  This reduces the number of iterations
       and keeps intermediate values as small as possible. */
    idx_t k = d;
    if (k > n - k) k = n - k;

    /* Compute C(n,k) multiplicatively, using a 128‑bit intermediate
       for the single multiplication before the division.  This
       protects against overflow of the seq_t intermediate (which may
       be uint64_t or an arbitrary-precision type). */
    seq_t result = 1;
    for (idx_t i = 1; i <= k; ++i) {
        /* temp holds result * (n - k + i) before the division.
           The product fits into 128 bits for all inputs that are
           relevant for this sequence. */
#ifdef __cplusplus
        /* (under big the old 128-bit intermediates cut values past 2^128) */
        result = result * (seq_t)(n - k + i) / (seq_t)i;
#else
        __int128 temp = (__int128)result * ( (__int128)n - k + i );
        result = (seq_t)(temp / i);
#endif
    }

    return result;
}
