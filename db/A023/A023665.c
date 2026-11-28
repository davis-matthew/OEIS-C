/*
 * A023665  Convolution of A000201 and A023533.
 * https://oeis.org/A023665
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A000201(j)*A023533(n-j+1), where
 *            A023533(k)=1 iff k=m(m+1)(m+2)/6 (k>=1), so a(n) = Sum_{m>=1,
 *            T(m)<=n} floor((n-T(m)+1)*phi), T(m)=m(m+1)(m+2)/6
 * Range:     u8 n <= 44, u16 n <= 2410, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A000201_a(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    uint64_t v = (uint64_t)(N + (r - N) / 2);
    return (seq_t)v;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    uint64_t m;
    for (m = 1; ; m++) {
        unsigned __int128 t = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (t > (unsigned __int128)n) break;
        idx_t j = (idx_t)((unsigned __int128)n - t + 1);
        sum += A000201_a(j);
    }
    return sum;
}
