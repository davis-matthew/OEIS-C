/*
 * A025120  a(n) = s(1)*t(n) + s(2)*t(n-1) + ... + s(k)*t(n-k+1), where k =
 *          floor(n/2), s = A000201 (lower Wythoff sequence), t = A023533.
 * https://oeis.org/A025120
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..ceil(n/2)} s(i)*t(n-i+1), s = A000201, where
 *            t(j) = 1 iff j+1 is a tetrahedral number m(m+1)(m+2)/6 (the
 *            alignment that matches the OEIS data). So a(n) = Sum s(n+2-T)
 *            over tetrahedral T <= n+1 with 1 <= n+2-T <= ceil(n/2)
 * Range:     u8 n <= 219, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A025120_lower_wythoff(uint64_t i)
{
    unsigned __int128 N = (unsigned __int128)i;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    uint64_t v = (uint64_t)(N + (r - N) / 2);
    return (seq_t)v;
}

seq_t a(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (uint64_t m = 1;; m++) {
        unsigned __int128 T = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (T > (unsigned __int128)n + 1) break;
        unsigned __int128 i = (unsigned __int128)n + 2 - T;
        if (i >= 1 && 2 * i <= (unsigned __int128)n + 1) {
            sum += A025120_lower_wythoff((uint64_t)i);
        }
    }
    return sum;
}
