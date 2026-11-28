/*
 * A344959  Positions of words in A341258 starting with 1 and ending with 1.
 * https://oeis.org/A344959
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that the word w(k) of A341258 starts with 1
 *            and ends with 1; found by scanning k upward (w(k) = bit(k)
 *            followed by w(parent(k)), root w(1)=0, w(2)=1)
 * Range:     u8 n <= 43, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344959_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344959_bit(uint64_t k)
{
    return (A344959_L(k + 1) - A344959_L(k) == 2) ? 0 : 1;
}

static uint64_t A344959_parent(uint64_t k)
{
    uint64_t L = A344959_L(k);
    if (A344959_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

static int A344959_ok(uint64_t k)
{
    if (k == 1) return 0;
    if (k == 2) return 1;
    if (A344959_bit(k) != 1) return 0;
    while (k > 2) k = A344959_parent(k);
    return k == 2;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t cnt = 0;
    uint64_t target = (uint64_t)n;
    while (cnt < target) {
        k++;
        if (A344959_ok(k)) cnt++;
    }
    return (seq_t)k;
}
