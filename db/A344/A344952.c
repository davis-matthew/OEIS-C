/*
 * A344952  Numbers k such that #0's > #1's in the k-th word in A341258.
 * https://oeis.org/A344952
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that w(k) in A341258 has more 0's than 1's;
 *            w(1)=0, w(2)=1, w(k)=0w(s'(k)) if k in A000201, 1w(t'(k)) if k
 *            in A001950; found by search
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344952_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344952_bit(uint64_t k)
{
    return (A344952_L(k + 1) - A344952_L(k) == 2) ? 0 : 1;
}

static uint64_t A344952_parent(uint64_t k)
{
    uint64_t L = A344952_L(k);
    if (A344952_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

/* returns 1 if word k has more 0s than 1s */
static int A344952_more_zeros(uint64_t k)
{
    long long d = 0;
    while (k > 2) {
        if (A344952_bit(k) == 0) d++; else d--;
        k = A344952_parent(k);
    }
    if (k == 1) d++; else d--;
    return d > 0;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t k = 0;
    while (cnt < (uint64_t)n) {
        k++;
        if (A344952_more_zeros(k)) cnt++;
    }
    return (seq_t)k;
}
