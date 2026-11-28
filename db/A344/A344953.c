/*
 * A344953  Positions of words in A341258 that end with 1.
 * https://oeis.org/A344953
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index k of the n-th word w(k) of A341258 that ends in 1;
 *            w(k) ends in 1 iff following parents (0w(s'(k)) / 1w(t'(k)))
 *            from k ends at w(2)=1; found by linear search
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344953_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344953_bit(uint64_t k)
{
    return (A344953_L(k + 1) - A344953_L(k) == 2) ? 0 : 1;
}

static uint64_t A344953_parent(uint64_t k)
{
    uint64_t L = A344953_L(k);
    if (A344953_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 1;
    uint64_t target = (uint64_t)n;
    for (;;) {
        k++;
        uint64_t j = k;
        while (j > 2) j = A344953_parent(j);
        if (j == 2) {
            count++;
            if (count == target) return (seq_t)k;
        }
    }
}
