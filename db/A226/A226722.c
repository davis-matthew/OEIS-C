/*
 * A226722  Positions of the numbers 2^n, for n >=0, in the joint ranking of
 *          all the numbers 2^h, 3^k, 5^k, for h >= 0, k >= 1.
 * https://oeis.org/A226722
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n + floor((n-1)*log_3(2)) + floor((n-1)*log_5(2)), each
 *            floor taken exactly from a convergent with denominator near 2^64
 * Range:     u8 n <= 124, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m;
    if (n < 1) return (seq_t)0;
    m = (uint64_t)n - 1;
    /* log_3(2) ~ 4640282259296926456 / 7354673373747273033 (it is larger) */
    /* log_5(2) ~ 1329339201633350533 / 3086630039907612845 (it is larger) */
    return (seq_t)n + (seq_t)beatty_u64(m, 4640282259296926456ULL, 7354673373747273033ULL, 1)
                    + (seq_t)beatty_u64(m, 1329339201633350533ULL, 3086630039907612845ULL, 1);
}
