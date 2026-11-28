/*
 * A156602  Triangle T(n, k, m) = t(n, m)/(t(k, m)*t(n-k, m)), where t(n, k) =
 *          Product_{j=1..n} p(j, k+1), p(n, x) = Sum_{j=0..n}
 *          (-1)^j*A053122(n, j)*x^j, and m = 8, read by rows.
 * https://oeis.org/A156602
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = t(n)/(t(k)*t(n-k)), t(n) = Product_{j=1..n} p(j), where
 *            p(j) = (-1)^(j+1)*s(j), s(j) = 7*s(j-1) - s(j-2), s(0) = 0, s(1)
 *            = 1 (p(j) = p(j, 9) with m = 8). Computed as Product_{i=1..k}
 *            p(n-k+i)/p(i) with gcd cancellation so intermediates never
 *            exceed the result
 * Range:     i8 n <= 10, i16 n <= 16, i32 n <= 30, i64 n <= 58, i128 n <= 110,
 *            big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (k > r - k) k = r - k;
    if (k == 0) return (seq_t)1;

    size_t R = (size_t)r, K = (size_t)k;
    seq_t *s = mem_new(seq_t, R + 1);
    s[0] = 0;
    s[1] = 1;
    for (size_t j = 2; j <= R; j++) s[j] = (seq_t)7 * s[j - 1] - s[j - 2];

    seq_t *num = mem_new(seq_t, K + 1);
    seq_t *den = mem_new(seq_t, K + 1);
    int neg = 0;
    for (size_t i = 1; i <= K; i++) {
        size_t ni = R - K + i;
        num[i] = s[ni];
        den[i] = s[i];
        if (ni % 2 == 0) neg ^= 1;
        if (i % 2 == 0) neg ^= 1;
    }

    for (size_t i = 1; i <= K; i++) {
        seq_t d = den[i];
        for (size_t j = 1; j <= K && d != 1; j++) {
            seq_t g = gcd(num[j], d);
            if (g != 1) {
                num[j] /= g;
                d /= g;
            }
        }
    }

    seq_t res = 1;
    for (size_t j = 1; j <= K; j++) res *= num[j];

    mem_free(s);
    mem_free(num);
    mem_free(den);
    return neg ? -res : res;
}
