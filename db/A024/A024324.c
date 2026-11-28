/*
 * A024324  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A023531, t = A000201 (lower Wythoff sequence).
 * https://oeis.org/A024324
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..floor((n+1)/2)} A023531(j)*A000201(n-j+1),
 *            where A023531(j)=1 iff j=m(m+3)/2 (m>=0),
 *            A000201(x)=floor(x*phi)
 * Range:     u8 n <= 40, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A000201_val(uint64_t x)
{
    unsigned __int128 N = (unsigned __int128)x;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    return (uint64_t)(N + (r - N) / 2);
}

seq_t a(idx_t n)
{
    uint64_t k = ((uint64_t)n + 1) / 2;
    seq_t sum = 0;
    uint64_t m;
    for (m = 1;; m++) {
        uint64_t j = m * (m + 3) / 2;
        if (j > k) break;
        sum += (seq_t)A000201_val((uint64_t)n + 1 - j);
    }
    return sum;
}
