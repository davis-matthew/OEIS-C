/*
 * A035037  Fourier coefficients of E_{gamma,2}^2*E_{0,4}.
 * https://oeis.org/A035037
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} A004011(k)*A035036(n-k), with A004011(0)=1,
 *            A004011(k)=24*sigma(odd part of k), A035036(0)=1,
 *            A035036(m)=-8*Sum_{d|m} d^5*(-1)^d
 * Range:     i8 n <= 2, i16 n <= 3, i32 n <= 19, i64 n <= 23, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    seq_t *x = mem_new(seq_t, n + 1);
    seq_t *y = mem_new(seq_t, n + 1);
    idx_t d, m, k;
    for (d = 1; d <= n; ++d) {
        seq_t kd = (seq_t)d;
        seq_t d5 = kd * kd * kd * kd * kd;
        seq_t t = (d & 1) ? (seq_t)8 * d5 : -(seq_t)8 * d5;
        for (m = d; m <= n; m += d) {
            y[m] += t;
            if (d & 1) x[m] += kd;
        }
    }
    x[0] = 1;
    y[0] = 1;
    for (k = 1; k <= n; ++k) x[k] = x[k] * 24;
    seq_t res = 0;
    for (k = 0; k <= n; ++k) res += x[k] * y[n - k];
    mem_free(x);
    mem_free(y);
    return res;
}
