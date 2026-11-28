/*
 * A286300  Square root of smallest square formed from n by incorporating all
 *          the digits of n in a new decimal number.
 * https://oeis.org/A286300
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = smallest k such that k² is the smallest square that
 *            contains all decimal digits of n (with multiplicity). For n
 *            itself a perfect square, a(n) = √n
 * Range:     u8 n <= 6, u16 n <= 176, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   ipow_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/ipow_i32.h"

/* Floor square root by binary search */
static inline seq_t floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

seq_t a(idx_t n)
{
    /* Count required digits of n */
    uint8_t need[10] = {0};
    idx_t t = n;
    if (t == 0) {               /* n = 0 (not used in OEIS) */
        need[0] = 1;
    } else {
        while (t > 0) {
            need[t % 10]++;
            t /= 10;
        }
    }

    /* Quick case: n is itself a perfect square */
    seq_t fsqrt = floor_sqrt((seq_t)n);      /* seq_t result */
    idx_t k0     = (idx_t)fsqrt;             /* floor sqrt fits in idx_t */
    if ((seq_t)k0 * (seq_t)k0 == (seq_t)n) {
        return fsqrt;                       /* a(n) = k0 */
    }

    /* the entry's program searches k from floor(sqrt(n)) up, so k^2 may be
       just below n (225 = 15^2 for 252); the old code started one higher */
    idx_t k = k0;

    for (;;) {
        seq_t sq = (seq_t)k * (seq_t)k;

        /* Count digits of the square */
        uint8_t have[10] = {0};
        seq_t x = sq;
        if (x == 0) {                     /* x = 0 (n = 0) */
            have[0] = 1;
        } else {
            while (x > 0) {
                int d = (int)(x % 10);
                have[d]++;
                x /= 10;
            }
        }

        /* Check whether all required digits are present */
        bool ok = true;
        for (int d = 0; d < 10; ++d) {
            if (have[d] < need[d]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            return (seq_t)k;                /* k is the desired root */
        }
        ++k;
    }
}
