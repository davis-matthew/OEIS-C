/*
 * A325829  "Sloping nonary numbers": write numbers in nonary under each other
 *          (right-justified), read diagonals in upward direction, convert to
 *          decimal.
 * https://oeis.org/A325829
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = sum_k d_k(n+k) 9^k over k with n+k >= 9^k, d_k(m) the base-9
 *            digit k of m
 * Range:     u8 n <= 240, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* base-9 digit k of a(n) is digit k of n + k (the row k below, read along
   the upward diagonal), for every k with n + k >= 9^k; this reproduces every
   b-file term. (The old closed form handled only the two lowest digits and
   was wrong from a(79) on.) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, k;
    unsigned __int128 pk = 1;                 /* 9^k */
    seq_t r = 0, w = 1;                       /* w = 9^k in seq_t */
    for (k = 0; ; k++) {
        unsigned __int128 m = (unsigned __int128)N + k;
        if (m < pk) break;
        r += (seq_t)(uint64_t)((m / pk) % 9) * w;
        pk *= 9;
        w *= 9;
    }
    return r;
}
