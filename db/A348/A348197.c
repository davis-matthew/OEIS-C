/*
 * A348197  Composition of the g.f. of A086246 with itself.
 * https://oeis.org/A348197
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   A(x) = F(F(x)), F(x) = (1 + x - sqrt(1-2x-3x^2))/2 (A086246),
 *            F(x)^2 = (1+x)F(x) - x - x^2; so with y = F(x): A = A^2 - y*A +
 *            y + y^2, A(0)=0, A(1)=1 (O(n^2) recurrence)
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 20, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A348197_c = NULL;
static size_t A348197_len = 0;

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    if (A348197_c == NULL || N >= A348197_len) {
        size_t L = N + 1;
        if (L < 64) L = 64;
        seq_t *y  = mem_new(seq_t, L);
        seq_t *y2 = mem_new(seq_t, L);
        seq_t *r  = mem_new(seq_t, L);
        size_t i, k;

        /* y = g.f. of A086246 */
        for (i = 0; i < L; i++) {
            if (i == 0) y[i] = 0;
            else if (i == 1 || i == 2) y[i] = 1;
            else {
                seq_t s = 0;
                for (k = 1; k < i; k++) s += y[k] * y[i - k];
                y[i] = s - y[i - 1];
            }
        }
        /* y^2 */
        for (i = 0; i < L; i++) {
            seq_t s = 0;
            for (k = 1; k < i; k++) s += y[k] * y[i - k];
            y2[i] = s;
        }
        /* r = A */
        for (i = 0; i < L; i++) {
            if (i == 0) { r[i] = 0; continue; }
            seq_t sq = 0, ya = 0;
            for (k = 1; k < i; k++) sq += r[k] * r[i - k];
            for (k = 1; k <= i; k++) ya += y[k] * r[i - k];
            r[i] = (sq + y[i] + y2[i]) - ya;
        }
        mem_free(y);
        mem_free(y2);
        if (A348197_c) mem_free(A348197_c);
        A348197_c = r;
        A348197_len = L;
    }
    return A348197_c[N];
}
