/*
 * A026301  Expansion of g.f. sqrt(V(x)), where V(x) = Sum_{n >= 0}
 *          A065409(n)*x^n.
 * https://oeis.org/A026301
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] sqrt(V(x)), V(x) = Sum A065409(n)*x^n, where
 *            A065409: n^2*(n-1)*v(n) = 8*(n-1)*(3n^2-n-1)*v(n-1) -
 *            128*n^2*(n-2)*v(n-2), v(0) = 1, v(1) = 8; a(0) = 1, a(m) = (v(m)
 *            - Sum_{k=1..m-1} a(k)*a(m-k)) / 2
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 16, u128 n <= 18,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 18 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *v = mem_new(seq_t, (size_t)n + 2);
    seq_t *s = mem_new(seq_t, (size_t)n + 2);
    v[0] = 1;
    v[1] = 8;
    for (idx_t i = 2; i <= n; i++) {
        seq_t ii = (seq_t)i;
        seq_t i2 = ii * ii;
        seq_t A = (seq_t)8 * (ii - 1) * ((seq_t)3 * i2 - ii - 1);
        seq_t B = (seq_t)128 * i2 * (ii - 2);
        seq_t D = i2 * (ii - 1);
        /* A*v1/D = A*(v1/D) + A*(v1%D)/D, likewise for B; the remainder
           parts stay small, the big parts are exact modulo the word size */
        seq_t phi = A * (v[i - 1] / D);
        seq_t plo = A * (v[i - 1] % D);
        seq_t qhi = B * (v[i - 2] / D);
        seq_t qlo = B * (v[i - 2] % D);
        if (plo >= qlo)
            v[i] = phi + (plo - qlo) / D - qhi;
        else
            v[i] = phi - qhi - (qlo - plo) / D;
    }
    s[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        seq_t t = v[m] / 2;
        for (idx_t k = 1; k <= (m - 1) / 2; k++)
            t -= s[k] * s[m - k];
        if ((m & 1) == 0)
            t -= (s[m / 2] * s[m / 2]) / 2;
        s[m] = t;
    }
    seq_t r = s[n];
    mem_free(v);
    mem_free(s);
    return r;
}
