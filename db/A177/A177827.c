/*
 * A177827  Sub-triangle of A060187 formed by taking every third-indexed term
 *          of every third row.
 * https://oeis.org/A177827
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   a(n) = T(3m+1, 3j+1) for n = m(m+1)/2 + j, 0 <= j <= m, where T
 *            is A060187: T(r,1) = T(r,r) = 1, T(r,k) = (2r-2k+1)*T(r-1,k-1) +
 *            (2k-1)*T(r-1,k)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 22, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = 0;
    while ((m + 1) * (m + 2) / 2 <= n) ++m;
    idx_t j = n - m * (m + 1) / 2;
    idx_t R = 3 * m + 1;
    idx_t K = 3 * j + 1;

    seq_t *T = mem_new(seq_t, R + 2);
    T[1] = 1;
    for (idx_t i = 2; i <= R; ++i) {
        for (idx_t k = i; k >= 1; --k) {
            if (k == i || k == 1) {
                T[k] = 1;
            } else {
                T[k] = (seq_t)(2 * i - 2 * k + 1) * T[k - 1]
                     + (seq_t)(2 * k - 1) * T[k];
            }
        }
    }
    seq_t res = T[K];
    mem_free(T);
    return res;
}
