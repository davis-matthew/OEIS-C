/*
 * A024688  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [ (n+1)/2 ],
 *          s = A000201 (lower Wythoff sequence), t = A014306.
 * https://oeis.org/A024688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n+1-i), k = floor((n+1)/2), s(i) =
 *            floor(i*phi) (A000201), t = A014306 (0 if argument is
 *            tetrahedral m(m+1)(m+2)/6, else 1)
 * Range:     u8 n <= 36, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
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

static unsigned __int128 A014306_tet(unsigned __int128 m)
{
    return m * (m + 1) * (m + 2) / 6;
}

static int A014306_a(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 lo = 0, hi = 5000000;
    while (lo < hi) {
        unsigned __int128 mid = lo + (hi - lo) / 2;
        if (A014306_tet(mid) < N) lo = mid + 1;
        else hi = mid;
    }
    return A014306_tet(lo) == N ? 0 : 1;
}

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    seq_t sum = 0;
    for (idx_t i = 1; i <= k; i++) {
        if (A014306_a(n + 1 - i))
            sum += A000201_a(i);
    }
    return sum;
}
