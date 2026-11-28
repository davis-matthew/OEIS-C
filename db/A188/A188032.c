/*
 * A188032  Positions of 0 in A188031; complement of A188033.
 * https://oeis.org/A188032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A188031(k) = 0, where A188031(k) =
 *            floor(k*r) - floor((k-11)*r) - 17, r = (1+sqrt(5))/2; found by a
 *            linear scan
 * Range:     u8 none, u16 n <= 12, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   ipow_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/ipow_i32.h"

static inline seq_t A188032_floor_sqrt(seq_t x)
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

/* floor(m*phi) for non-negative m */
static inline seq_t A188032_fphi(seq_t m)
{
    seq_t s = A188032_floor_sqrt((seq_t)5 * m * m);
    return (m + s) / (seq_t)2;
}

/* A188031(k) for k >= 1 (value is 0 or 1) */
static inline int A188032_a031(idx_t k)
{
    seq_t fn = A188032_fphi((seq_t)k);
    if (k <= 10) {
        /* floor(-j*phi) = -(floor(j*phi)+1), j = 11-k */
        seq_t fp = A188032_fphi((seq_t)(11 - k));
        /* fn - fm - 17 = fn + fp + 1 - 17 */
        return (fn + fp + (seq_t)1 == (seq_t)17) ? 0 : 1;
    } else {
        seq_t fm = A188032_fphi((seq_t)(k - 11));
        return (fn - fm == (seq_t)17) ? 0 : 1;
    }
}

seq_t a(idx_t n)
{
    idx_t cnt = 0;
    idx_t k = 0;
    while (cnt < n) {
        k++;
        if (A188032_a031(k) == 0)
            cnt++;
    }
    return (seq_t)k;
}
