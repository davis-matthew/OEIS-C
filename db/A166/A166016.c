/*
 * A166016  Inverse permutation to A138609.
 * https://oeis.org/A166016
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A138609. With r = (n-1) mod 4 and q =
 *            floor((n-1)/4): if r < 2, n is term k = 2q+r+1 of A042963, found
 *            in odd row t = 2j-1, where j = floor(sqrt(k-1))+1, at pos =
 *            k-(j-1)^2; if r >= 2, n is term k = 2q+r-1 of A014601, found in
 *            even row t = 2j, the least j with j(j+1) >= k,...
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A166016_isqrt(idx_t x)
{
    if (x < 2) return x;
    idx_t r = x, y = (r + x / r) / 2;
    while (y < r) { r = y; y = (r + x / r) / 2; }
    while (r * r > x) --r;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r;
}

seq_t a(idx_t n)
{
    idx_t q = (n - 1) / 4;
    idx_t r = (n - 1) % 4;
    idx_t k = 2 * q + ((r & 1) ? 2 : 1);
    idx_t t, pos;
    if (r < 2) {
        idx_t j = A166016_isqrt(k - 1) + 1;
        pos = k - (j - 1) * (j - 1);
        t = 2 * j - 1;
    } else {
        idx_t j = A166016_isqrt(k);
        if (j < 1) j = 1;
        while (j * (j + 1) < k) ++j;
        while (j > 1 && (j - 1) * j >= k) --j;
        pos = k - (j - 1) * j;
        t = 2 * j;
    }
    return (seq_t)t * ((seq_t)t - 1) / 2 + (seq_t)pos;
}
