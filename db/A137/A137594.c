/*
 * A137594  Triangle read by rows: A007318 * A136717.
 * https://oeis.org/A137594
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(m) = T(r,k), m = r(r+1)/2 + k, 0<=k<=r; T(r,k) = Sum_{j=0..r}
 *            C(r,j)*B(j,k), where B(j,k) = A136717(j+1,k+1), computed by the
 *            Jansson recurrence (rows of A136717 indexed from 1)
 * Range:     u8 n <= 17, u16 n <= 40, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n)
        r++;
    idx_t k = n - r * (r + 1) / 2;
    idx_t col = k + 1;

    seq_t *C = mem_new(seq_t, r + 2);
    seq_t *prev = mem_new(seq_t, r + 3);
    seq_t *cur = mem_new(seq_t, r + 3);

    /* Pascal row r */
    C[0] = 1;
    for (idx_t i = 1; i <= r; i++)
        for (idx_t j = i; j >= 1; j--)
            C[j] = C[j] + C[j - 1];

    seq_t result = 0;
    for (idx_t m = 1; m <= r + 1; m++) {
        if (m == 1) {
            cur[1] = 1;
        } else {
            idx_t t = m / 3;
            idx_t r3 = m % 3;
            idx_t L = m - t;
            for (idx_t c = 1; c <= m; c++) {
                if (c < L) { cur[c] = 0; continue; }
                seq_t coef1, coef2;
                if (r3 == 0) {
                    coef1 = (seq_t)(c + 1 - 2 * t);
                    coef2 = (seq_t)(5 * t - c);
                } else if (r3 == 1) {
                    coef1 = (seq_t)(c - 2 * t);
                    coef2 = (seq_t)(5 * t + 2 - c);
                } else {
                    coef1 = (seq_t)(c - 1 - 2 * t);
                    coef2 = (seq_t)(5 * t + 4 - c);
                }
                seq_t v = 0;
                if (c <= m - 1) v = v + coef1 * prev[c];
                if (c >= 2) v = v + coef2 * prev[c - 1];
                cur[c] = v;
            }
        }
        if (col <= m)
            result = result + C[m - 1] * cur[col];
        seq_t *tmp = prev; prev = cur; cur = tmp;
    }

    mem_free(C);
    mem_free(prev);
    mem_free(cur);
    return result;
}
