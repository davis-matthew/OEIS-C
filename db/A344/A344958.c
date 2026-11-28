/*
 * A344958  Positions of words in A341258 starting with 1 and ending with 0.
 * https://oeis.org/A344958
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k >= 3 such that the A341258 word w(k) starts with 1
 *            and ends with 0 (w(k)=bit(k) w(parent(k)); ends in 0 iff the
 *            root is w(1)); computed by a linear search
 * Range:     u8 n <= 54, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344958_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344958_bit(uint64_t k)
{
    return (A344958_L(k + 1) - A344958_L(k) == 2) ? 0 : 1;
}

static uint64_t A344958_parent(uint64_t k)
{
    uint64_t L = A344958_L(k);
    if (A344958_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    uint64_t k = 2;
    uint64_t cnt = 0;
    while (cnt < (uint64_t)n) {
        k++;
        if (A344958_bit(k) != 1) continue;
        uint64_t r = k;
        while (r > 2) r = A344958_parent(r);
        if (r == 1) cnt++;
    }
    return (seq_t)k;
}
