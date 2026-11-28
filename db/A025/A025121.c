/*
 * A025121  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2
 *          ], s = A000201 (lower Wythoff sequence), t = A014306.
 * https://oeis.org/A025121
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor((n+1)/2)} A000201(i)*A014306(n-i+2), with
 *            A000201(i)=floor(i*phi), A014306(m)=0 if m is tetrahedral else 1
 *            (indexing inferred from the listed terms)
 * Range:     u8 n <= 36, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A000201_f(uint64_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    return (uint64_t)(N + (r - N) / 2);
}

static unsigned A014306_f(uint64_t x)
{
    if (x == 0) return 0;
    uint64_t m = 1;
    for (;;) {
        unsigned __int128 p = (unsigned __int128)m * (m + 1) * (m + 2) / 6;
        if (p == x) return 0;
        if (p > x) return 1;
        m++;
    }
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t k = (N + 1) / 2;
    seq_t sum = 0;
    for (uint64_t i = 1; i <= k; i++) {
        if (A014306_f(N - i + 2))
            sum += (seq_t)A000201_f(i);
    }
    return sum;
}
