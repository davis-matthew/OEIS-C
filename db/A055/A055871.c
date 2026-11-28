/*
 * A055871  Row sums of signed Fibonomial triangle A055870.
 * https://oeis.org/A055871
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, easy
 * Formula:   a(n) = Sum_{m=0..n} A055870(n, m) = Sum_{m=0..n}
 *            (-1)^floor((m+1)/2) * [n,m]_F, where [n,m]_F = Prod_{i=1..m}
 *            Fib(n+1-i)/Fib(i) is the Fibonomial coefficient. Since [n,m]_F =
 *            [n,n-m]_F, the code pairs each m with n-m: a(n) = Sum_{m<n/2}
 *            (s(m)+s(n-m)) [n,m]_F + [n even] s(n/2) [n,n/2]_F, where s(m...
 * Range:     i8 n <= 6, i16 n <= 9, i32 n <= 13, i64 n <= 19, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static int A055871_sgn(idx_t m)
{
    return ((((m + 1) >> 1) & 1) != 0) ? -1 : 1;
}

seq_t a(idx_t n)
{
    idx_t i, m;
    seq_t *f = mem_new(seq_t, n + 2);
    f[0] = 0;
    f[1] = 1;
    for (i = 2; i <= n + 1; ++i) f[i] = f[i - 1] + f[i - 2];

    idx_t half = n / 2;
    seq_t res = 1;   /* [n,m]_F, starting at m = 0 */
    seq_t sum = 0;

    for (m = 0; ; ++m) {
        if (2 * m < n) {
            int c = A055871_sgn(m) + A055871_sgn(n - m);
            if (c == 2) sum += res * 2;
            else if (c == -2) sum -= res * 2;
        } else if (2 * m == n) {
            if (A055871_sgn(m) > 0) sum += res;
            else sum -= res;
        }
        if (m >= half) break;
        /* [n,m+1]_F = [n,m]_F * Fib(n-m) / Fib(m+1) */
        seq_t top = f[n - m];
        seq_t bottom = f[m + 1];
        seq_t g = gcd(top, bottom);
        if (g > 1) {
            top /= g;
            bottom /= g;
        }
        seq_t g2 = gcd(res, bottom);
        if (g2 > 1) {
            res /= g2;
            bottom /= g2;
        }
        res = res * top;
        res = res / bottom;
    }
    mem_free(f);
    return sum;
}
