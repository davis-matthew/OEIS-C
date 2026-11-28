/*
 * A344957  Positions of words in A341258 starting with 0 and ending with 1.
 * https://oeis.org/A344957
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that w(k) starts with 0 and ends with 1,
 *            where w(1)=0, w(2)=1, w(k)=0w(s'(k)) if k in A000201,
 *            w(k)=1w(t'(k)) if k in A001950 (A341258 words); computed by
 *            direct scan over k
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344957_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344957_bit(uint64_t k)
{
    return (A344957_L(k + 1) - A344957_L(k) == 2) ? 0 : 1;
}

static uint64_t A344957_parent(uint64_t k)
{
    uint64_t L = A344957_L(k);
    if (A344957_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t k = 2;
    for (;;) {
        k++;
        if (A344957_bit(k) != 0) continue;
        uint64_t j = k;
        while (j > 2) j = A344957_parent(j);
        if (j == 2) {
            cnt++;
            if (cnt == (uint64_t)n) return (seq_t)k;
        }
    }
}
