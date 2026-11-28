/*
 * A341418  Triangle read by rows: T(n, m) gives the sum of the weights of
 *          weighted compositions of n with m parts from generalized
 *          pentagonal numbers {A001318(k)}_{k>=1}.
 * https://oeis.org/A341418
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl, easy
 * Formula:   T(n,m) = [x^n] G(x)^m with G(x) = 1 - Product_{j>=1}(1-x^j) =
 *            Sum_{j>=1} (-1)^(j+1) (x^(j(3j-1)/2) + x^(j(3j+1)/2)); a(k) is
 *            the triangle read by rows, 1 <= m <= n
 * Range:     i8 n <= 78, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* locate row r and column c (1-based) */
    size_t r = 1;
    while ((idx_t)r * (idx_t)(r + 1) / 2 < n) r++;
    size_t c = (size_t)(n - (idx_t)r * (idx_t)(r - 1) / 2);

    /* sparse G: positions and signs up to degree r */
    size_t cap = 2 * r + 4;
    size_t *pos = mem_new(size_t, cap);
    int *sg = mem_new(int, cap);
    size_t cnt = 0;
    for (size_t j = 1;; j++) {
        size_t g1 = j * (3 * j - 1) / 2;
        size_t g2 = j * (3 * j + 1) / 2;
        if (g1 > r) break;
        int s = (j & 1) ? 1 : -1;
        pos[cnt] = g1; sg[cnt] = s; cnt++;
        if (g2 <= r) { pos[cnt] = g2; sg[cnt] = s; cnt++; }
    }

    seq_t *P = mem_new(seq_t, r + 1);
    seq_t *Q = mem_new(seq_t, r + 1);
    P[0] = 1;
    for (size_t m = 1; m <= c; m++) {
        for (size_t i = 0; i <= r; i++) Q[i] = 0;
        for (size_t i = 0; i <= r; i++) {
            if (P[i] == 0) continue;
            for (size_t k = 0; k < cnt; k++) {
                size_t t = i + pos[k];
                if (t > r) break;
                if (sg[k] > 0) Q[t] += P[i];
                else Q[t] -= P[i];
            }
        }
        seq_t *tmp = P; P = Q; Q = tmp;
    }
    seq_t res = P[r];
    mem_free(P);
    mem_free(Q);
    mem_free(pos);
    mem_free(sg);
    return res;
}
