/*
 * A156599  Triangle T(n, k, m) = t(n, m)/(t(k, m)*t(n-k, m)), where t(n, k) =
 *          Product_{j=1..n} p(j, k+1), p(n, x) = Sum_{j=0..n}
 *          (-1)^j*A053122(n, j)*x^j, and m = 5, read by rows.
 * https://oeis.org/A156599
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, less
 * Formula:   T(n,k) = (-1)^(k*(n-k)) * Prod_{i=1..k} U(n-k+i)/U(i), * where
 *            U(0) = 0, U(1) = 1, U(j) = 4*U(j-1) - U(j-2) (Lucas U-sequence
 *            for x = 4, A001353). * Since p(j, 6) = (-1)^j * U(j+1), this
 *            matches T(n,k,5) = t(n,5)/(t(k,5)*t(n-k,5))
 * Range:     i8 n <= 11, i16 n <= 22, i32 n <= 47, i64 n <= 82, i128 n <= 159,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n >= r + 1) { n -= r + 1; r++; }
    size_t R = (size_t)r;
    size_t k = (size_t)n;
    int neg = (int)((k * (R - k)) & 1);
    if (R - k < k) k = R - k;
    if (k == 0) return (seq_t)1;

    seq_t *u = mem_new(seq_t, R + 1);
    u[0] = 0;
    u[1] = 1;
    for (size_t j = 2; j <= R; j++) u[j] = 4 * u[j - 1] - u[j - 2];

    seq_t f = 1;
    for (size_t i = 1; i <= k; i++) {
        seq_t num = u[R - k + i];
        seq_t den = u[i];
        seq_t g = gcd(num, den);
        num /= g;
        den /= g;
        f = (f / den) * num;
    }
    mem_free(u);
    if (neg) f = -f;
    return f;
}
