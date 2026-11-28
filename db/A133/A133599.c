/*
 * A133599  A097806 * A133080 * A007318.
 * https://oeis.org/A133599
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_j (P*I)(n,j)*C(j-1,k-1), where P = A097806
 *            (bidiagonal: 1 at k=n and k=n-1), I = A133080 (1 at k=n, and at
 *            k=n-1 if n is even); a(m) is T(n,k) read by rows, 1 <= k <= n
 * Range:     u8 n <= 49, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   binomial, isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/binomial.h"
#include "../utils/isqrt.h"

static seq_t A133599_term(idx_t j, idx_t c, idx_t k)
{
    /* c * C(j-1, k-1), zero if out of range */
    if (c == 0 || j < 1 || k > j) return (seq_t)0;
    return (seq_t)c * binomial(j - 1, k - 1);
}

seq_t a(idx_t n)
{
    idx_t r = isqrt(2 * n);
    if (r < 1) r = 1;
    while (r * (r - 1) / 2 >= n) r--;
    while (r * (r + 1) / 2 < n) r++;
    idx_t k = n - r * (r - 1) / 2;

    seq_t res = 0;
    res += A133599_term(r, 1, k);
    if (r >= 2) {
        idx_t c = 1 + ((r & 1u) == 0 ? 1 : 0);
        res += A133599_term(r - 1, c, k);
    }
    if (r >= 3 && (((r - 1) & 1u) == 0))
        res += A133599_term(r - 2, 1, k);
    return res;
}
