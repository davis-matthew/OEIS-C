/*
 * A341259  Number of 0's in n-th word defined at A341258.
 * https://oeis.org/A341259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 0's in w(n), where w(1)=0, w(2)=1,
 *            w(k)=0w(s'(k)) if k in A000201, w(k)=1w(t'(k)) if k in A001950
 *            (A341258); computed by walking the parent chain of n
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A341259_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A341259_bit(uint64_t k)
{
    return (A341259_L(k + 1) - A341259_L(k) == 2) ? 0 : 1;
}

static uint64_t A341259_parent(uint64_t k)
{
    uint64_t L = A341259_L(k);
    if (A341259_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    uint64_t zeros = 0;
    while (k > 2) {
        if (A341259_bit(k) == 0) zeros++;
        k = A341259_parent(k);
    }
    if (k == 1) zeros++;
    return (seq_t)zeros;
}
