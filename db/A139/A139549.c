/*
 * A139549  Triangle read by rows: T(n,k) = if n>=2*k and n<2*k*A014963(k-1)
 *          then k else 1 T(n,0)=1.
 * https://oeis.org/A139549
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = k if n >= 2k and n < 2*k*A014963(k), else 1; T(n,0)=1.
 *            Row n has n+1 entries; a(m) is entry k of row r where r(r+1)/2 +
 *            k = m
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

static idx_t A014963_val(idx_t n)
{
    if (n <= 1)
        return 1;
    idx_t spf = 0;
    for (idx_t i = 2; i <= n / i; ++i) {
        if (n % i == 0) {
            spf = i;
            break;
        }
    }
    if (spf == 0)
        return n;
    idx_t t = n;
    while (t % spf == 0)
        t /= spf;
    return (t == 1) ? spf : 1;
}

seq_t a(idx_t m)
{
    idx_t r = (isqrt(8 * m + 1) - 1) / 2;
    while (r * (r + 1) / 2 > m) --r;
    while ((r + 1) * (r + 2) / 2 <= m) ++r;
    idx_t k = m - r * (r + 1) / 2;
    if (k == 0)
        return (seq_t)1;
    if (r >= 2 * k && r < 2 * k * A014963_val(k))
        return (seq_t)k;
    return (seq_t)1;
}
