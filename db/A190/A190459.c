/*
 * A190459  Positions of 1 in A190457.
 * https://oeis.org/A190459
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190457(m) = 1, where A190457(m) =
 *            floor((4m+3)*phi) - 4*floor(m*phi) - 4; found by linear search
 * Range:     u8 none, u16 n <= 7, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/isqrt_seq.h"

/* floor(k*phi) = (k + floor(sqrt(5*k*k)))/2 */
static seq_t A190459_floor_phi(seq_t k)
{
    seq_t s = isqrt_seq((seq_t)5 * k * k);
    return (k + s) / 2;
}

static seq_t A190459_val(seq_t m)
{
    seq_t fm = A190459_floor_phi(m);
    seq_t fq = A190459_floor_phi((seq_t)4 * m + 3);
    return fq - (seq_t)4 * fm - (seq_t)4;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n)
    {
        m++;
        if (A190459_val(m) == 1)
            count++;
    }
    return m;
}
