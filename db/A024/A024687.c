/*
 * A024687  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n+1-k), where k =
 *          floor((n+1)/2), s = A000201 (lower Wythoff sequence), t = A023533.
 * https://oeis.org/A024687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..floor((n+1)/2)} A000201(k)*A023533(n-k+1),
 *            A000201(k)=floor(k*phi), A023533(m)=1 iff m=j(j+1)(j+2)/6;
 *            summed over tetrahedral m=n-k+1
 * Range:     u8 n <= 220, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A000201_val(uint64_t k)
{
    unsigned __int128 N = (unsigned __int128)k;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    return (uint64_t)(N + (r - N) / 2);
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    uint64_t kmax = ((uint64_t)n + 1) / 2;
    uint64_t j;
    for (j = 1;; j++) {
        unsigned __int128 T = (unsigned __int128)j * (j + 1) * (j + 2) / 6;
        if (T > (unsigned __int128)n) break;
        uint64_t k = (uint64_t)n + 1 - (uint64_t)T;
        if (k >= 1 && k <= kmax) {
            sum += (seq_t)A000201_val(k);
        }
    }
    return sum;
}
