/*
 * A136256  Triangle of the coefficients [x^k] of the linear form
 *          (x*B_{n-1}(x)-(d/dx) B_n(x)) of the polynomials defined in
 *          A137276, 0<=k<=n.
 * https://oeis.org/A136256
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, tabl, sign
 * Formula:   T(n,k) = [x^k] (x*B_{n-1}(x) - B_n'(x)) = A137276(n-1,k-1) -
 *            (k+1)*A137276(n,k+1), 0<=k<=n; A137276(n,k) =
 *            (-1)^((n-k)/2)*(C(m,d) - 3*C(m-1,d-1)), m=(n+k)/2, d=(n-k)/2
 *            (n-k even, else 0), read by rows
 * Range:     i8 n <= 77, i16 n <= 77, i32 n <= 77, i64 n <= 77, i128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/binomial.h"

static seq_t A137276_T(long long n, long long k)
{
    if (n < 0 || k < 0 || k > n) return (seq_t)0;
    if (((n - k) & 1LL) != 0) return (seq_t)0;
    long long d = (n - k) / 2;
    long long m = (n + k) / 2;
    seq_t v = binomial((idx_t)m, (idx_t)d);
    if (d > 0) {
        v = v - (seq_t)3 * binomial((idx_t)(m - 1), (idx_t)(d - 1));
    }
    if (d & 1LL) v = -v;
    return v;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    /* find row r with r(r+1)/2 <= n < (r+1)(r+2)/2 */
    while ((unsigned __int128)(r + 1) * (r + 2) / 2 <= (unsigned __int128)n) {
        ++r;
    }
    idx_t off = (idx_t)((unsigned __int128)r * (r + 1) / 2);
    long long k = (long long)(n - off);
    long long row = (long long)r;

    seq_t res = (seq_t)0;
    if (row >= 1 && k >= 1) {
        res = A137276_T(row - 1, k - 1);
    }
    res = res - (seq_t)(k + 1) * A137276_T(row, k + 1);
    return res;
}
