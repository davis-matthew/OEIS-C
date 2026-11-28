/*
 * A156379  Numerator of Euler(n, 5/16).
 * https://oeis.org/A156379
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, frac
 * Formula:   a(n) = numerator of Euler(n,5/16) = N/2^v where N = sum_{k even}
 *            binomial(n,k)*E_k*8^k*(-3)^(n-k), E_k = Euler secant numbers
 *            (E_0=1, sum_{i} binomial(m,2i)E_{2i}=0), and 2^v is the power of
 *            2 (at most 16^n) shared with 16^n
 * Range:     i8 n <= 2, i16 n <= 4, i32 n <= 7, i64 n <= 13, i128 n <= 22,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *E   = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t *p8  = mem_new(seq_t, N + 1);
    seq_t *m3  = mem_new(seq_t, N + 1);

    p8[0] = 1; m3[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        p8[i] = p8[i - 1] * 8;
        m3[i] = m3[i - 1] * (-3);
    }

    row[0] = 1;
    E[0] = 1;
    for (size_t m = 1; m <= N; ++m) {
        for (size_t j = m; j >= 1; --j) {
            if (j == m) row[j] = 1;
            else row[j] = row[j] + row[j - 1];
        }
        row[0] = 1;
        if ((m & 1) == 0) {
            seq_t s = 0;
            for (size_t i = 0; i < m / 2; ++i) s += row[2 * i] * E[2 * i];
            E[m] = -s;
        }
    }

    seq_t sum = 0;
    for (size_t k = 0; k <= N; k += 2) {
        sum += row[k] * E[k] * p8[k] * m3[N - k];
    }

    seq_t res = sum;
    size_t lim = 4 * N;
    size_t cnt = 0;
    if (res != 0) {
        while (cnt < lim && (res % 2) == 0) {
            res /= 2;
            ++cnt;
        }
    }

    mem_free(E);
    mem_free(row);
    mem_free(p8);
    mem_free(m3);
    return res;
}
