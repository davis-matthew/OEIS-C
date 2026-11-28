/*
 * A023666  Convolution of A000201 and A014306.
 * https://oeis.org/A023666
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A000201(k)*A014306(n-k+1), where A000201(k)
 *            = floor(k*phi), A014306(m) = 0 if m is tetrahedral, else 1
 * Range:     u8 n <= 20, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_u128.h"

static seq_t A000201_f(idx_t n)
{
    unsigned __int128 N = (unsigned __int128)n;
    unsigned __int128 r = isqrt_u128(5 * N * N);
    uint64_t v = (uint64_t)(N + (r - N) / 2);
    return (seq_t)v;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t k;
    for (k = 1; k <= n; k++) s += A000201_f(k);
    /* subtract terms where m = n-k+1 is tetrahedral (m >= 1) */
    for (idx_t j = 1;; j++) {
        unsigned __int128 t = (unsigned __int128)j * (j + 1) * (j + 2) / 6;
        if (t > (unsigned __int128)n) break;
        idx_t m = (idx_t)t;
        s -= A000201_f(n + 1 - m);
    }
    return s;
}
