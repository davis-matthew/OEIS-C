/*
 * A046900  Triangle inverse to that in A046899.
 * https://oeis.org/A046900
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, easy, nice
 * Formula:   a(n) = T(r,k) * (2r)!/r!, where T = inverse of the
 *            lower-triangular matrix B(r,k) = binomial(r+k,k), k<=r, and n =
 *            r(r+1)/2 + k. T is found by forward substitution (B*T = I) in
 *            exact reduced fractions
 * Range:     i8 n <= 10, i16 n <= 21, i32 n <= 45, i64 n <= 52, i128 n <= 52,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 52 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

static seq_t A046900_g(seq_t a, seq_t b)
{
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        seq_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *num = mem_new(seq_t, (size_t)r + 1);
    seq_t *den = mem_new(seq_t, (size_t)r + 1);

    for (idx_t j = k; j <= r; j++) {
        seq_t cj = binomial(2 * j, j);
        seq_t p = 0, q = 1;
        if (j == k) {
            p = -1; /* delta term: M = (1 - 0)/C; use sum = -1 so that -sum = 1 */
        } else {
            for (idx_t i = k; i < j; i++) {
                seq_t L = binomial(j + i, i);
                seq_t g = A046900_g(L, den[i]);
                seq_t c = (L / g) * num[i];
                seq_t d = den[i] / g;
                seq_t g2 = A046900_g(q, d);
                p = p * (d / g2) + c * (q / g2);
                q = q / g2 * d;
                seq_t g3 = A046900_g(p, q);
                if (g3 > 1) { p /= g3; q /= g3; }
            }
        }
        seq_t nu = -p;
        seq_t de = q * cj;
        seq_t g = A046900_g(nu, de);
        if (g > 1) { nu /= g; de /= g; }
        num[j] = nu;
        den[j] = de;
    }

    seq_t D = 1;
    for (idx_t i = 1; i <= r; i++) D *= (seq_t)(r + i);
    seq_t res = num[r] * (D / den[r]);

    mem_free(num);
    mem_free(den);
    return res;
}
