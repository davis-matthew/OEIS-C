/*
 * A344956  Positions of words in A341258 starting with 0 and ending with 0.
 * https://oeis.org/A344956
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that word w(k) of A341258 begins with 0 and
 *            ends with 0 (found by scanning k=1,2,3,...)
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344956_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344956_bit(uint64_t k)
{
    return (A344956_L(k + 1) - A344956_L(k) == 2) ? 0 : 1;
}

static uint64_t A344956_parent(uint64_t k)
{
    uint64_t L = A344956_L(k);
    if (A344956_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t count = 0;
    uint64_t target = (uint64_t)n;
    for (;;) {
        k++;
        int first;
        if (k == 1) first = 0;
        else if (k == 2) first = 1;
        else first = A344956_bit(k);
        if (first != 0) continue;
        uint64_t j = k;
        while (j > 2) j = A344956_parent(j);
        /* root 1 -> last letter 0; root 2 -> last letter 1 */
        if (j == 1) {
            count++;
            if (count == target) return (seq_t)k;
        }
    }
}
