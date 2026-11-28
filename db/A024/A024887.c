/*
 * A024887  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A023531, t = A000201 (lower Wythoff sequence).
 * https://oeis.org/A024887
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} s(i)*t(n-i+1), s(i)=1 iff
 *            i=m(m+3)/2 (A023531), t(j)=floor(j*phi) (A000201)
 * Range:     u8 n <= 40, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 63 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A000201_t(uint64_t j)
{
    unsigned __int128 N = (unsigned __int128)j;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    return (uint64_t)(N + (r - N) / 2);
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    uint64_t k = (uint64_t)n / 2;
    uint64_t m;
    for (m = 1; ; m++) {
        uint64_t i = m * (m + 3) / 2;
        if (i > k) break;
        sum += (seq_t)A000201_t((uint64_t)n - i + 1);
    }
    return sum;
}
