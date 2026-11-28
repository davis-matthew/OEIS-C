/*
 * A192575  Triangle T(n,0) = A040000(n), T(n,k) = 0 (odd-numbered columns);
 *          T(n,k) = (-1)^(k/2)*A110813(n-k/2-1,k/2-1) (even-numbered columns,
 *          k>0).
 * https://oeis.org/A192575
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, easy
 * Formula:   T(r,0) = A040000(r); T(r,2j+1) = 0; T(r,2j) =
 *            (-1)^j*binomial(r-j-1,j-1)*(2*r-3*j)/j for j > 0; a(n) = T(r,c)
 *            where n = r*(r+1)/2 + c, 0 <= c <= r
 * Range:     i8 n <= 65, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   binomial, isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/isqrt.h"

static seq_t A192575_T(idx_t r, idx_t c)
{
    idx_t j;
    seq_t b, v;
    if (c & 1) return 0;
    if (c == 0) return (r == 0) ? (seq_t)1 : (seq_t)2;
    j = c / 2;
    if (r < j + 1 || j - 1 > r - j - 1) return 0;
    b = binomial(r - j - 1, j - 1);
    v = b * ((seq_t)2 * (seq_t)r - (seq_t)3 * (seq_t)j) / (seq_t)j;
    return (j & 1) ? -v : v;
}

seq_t a(idx_t n)
{
    idx_t r = (isqrt(8 * n + 1) - 1) / 2;
    idx_t c;
    while (r > 0 && r * (r + 1) / 2 > n) r--;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    c = n - r * (r + 1) / 2;
    return A192575_T(r, c);
}
