/*
 * A344951  Numbers k such that #0's < #1's in the k-th word in A341258.
 * https://oeis.org/A344951
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that #0's < #1's in w(k), where w(1)=0,
 *            w(2)=1, w(k)=0w(s'(k)) if k in A000201, w(k)=1w(t'(k)) if k in
 *            A001950 (A341258); computed by search over k
 * Range:     u8 n <= 57, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A344951_L(uint64_t k)
{
    unsigned __int128 K = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * K * K);
    return (uint64_t)((K + r) / 2);
}

static int A344951_bit(uint64_t k)
{
    return (A344951_L(k + 1) - A344951_L(k) == 2) ? 0 : 1;
}

static uint64_t A344951_parent(uint64_t k)
{
    uint64_t L = A344951_L(k);
    if (A344951_bit(k) == 0) return L - k;
    return 2 * k - 1 - L;
}

/* returns 1 if word w(k) has fewer 0's than 1's */
static int A344951_test(uint64_t k)
{
    long long diff = 0; /* ones - zeros */
    while (k > 2) {
        if (A344951_bit(k)) diff++; else diff--;
        k = A344951_parent(k);
    }
    if (k == 1) diff--; else diff++;
    return diff > 0;
}

seq_t a(idx_t n)
{
    uint64_t k = 0;
    uint64_t cnt = 0;
    while (cnt < (uint64_t)n) {
        k++;
        if (A344951_test(k)) cnt++;
    }
    return (seq_t)k;
}
