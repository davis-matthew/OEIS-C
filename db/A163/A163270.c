/*
 * A163270  First column in matrix inverse of (A047999*A154990).
 * https://oeis.org/A163270
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Fubini(popcount(n-1)), where Fubini(k) (A000670) is the
 *            ordered Bell number: F(0) = 1, F(m) = Sum_{j=1..m}
 *            binomial(m,j)*F(m-j)
 * Range:     u8 n <= 31, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t x = n - 1;
    int k = 0;
    while (x) { k += (int)(x & 1); x >>= 1; }

    seq_t *C = mem_new(seq_t, (size_t)k + 2);
    seq_t *F = mem_new(seq_t, (size_t)k + 2);
    C[0] = 1;
    F[0] = 1;
    for (int m = 1; m <= k; m++) {
        /* update Pascal row in place to row m */
        for (int j = m; j >= 1; j--) {
            C[j] = C[j] + ((j <= m - 1) ? C[j - 1] : (seq_t)0);
            if (j == m) C[j] = 1;
        }
        /* note: for j<m, C[j] (old row m-1 value) + C[j-1] (old value) requires descending order */
        seq_t s = 0;
        for (int j = 1; j <= m; j++) s += C[j] * F[m - j];
        F[m] = s;
    }
    seq_t r = F[k];
    mem_free(C);
    mem_free(F);
    return r;
}
