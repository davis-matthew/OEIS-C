/*
 * A134380  A007318 * A084938.
 * https://oeis.org/A134380
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=k..n} C(n,j)*B(j,k), where B = A084938 with
 *            B(0,0)=1, B(m,0)=0 for m>0, B(m,k) = Sum_{j=0..m-k}
 *            j!*B(m-j-1,k-1) for k>=1; a(n) = T(r,k) with n = r*(r+1)/2 + k
 * Range:     u8 n <= 21, u16 n <= 45, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t r = 0;
    idx_t cum = 0;
    while (cum + (r + 1) <= n) {
        cum += r + 1;
        r++;
    }
    idx_t k = n - cum;
    idx_t w = r + 1;

    seq_t *B = mem_new(seq_t, w * w);
    seq_t *fact = mem_new(seq_t, w + 1);
    seq_t *bin = mem_new(seq_t, w + 1);

    fact[0] = 1;
    for (idx_t i = 1; i <= r; i++) fact[i] = fact[i - 1] * (seq_t)i;

    for (idx_t m = 0; m <= r; m++) {
        if (m == 0) B[0] = 1;
        else B[m * w] = 0;
        for (idx_t c = 1; c <= m; c++) {
            seq_t sum = 0;
            for (idx_t j = 0; j <= m - c; j++)
                sum += fact[j] * B[(m - j - 1) * w + (c - 1)];
            B[m * w + c] = sum;
        }
    }

    /* Pascal row r, additively */
    bin[0] = 1;
    for (idx_t i = 1; i <= r; i++) {
        bin[i] = 1;
        for (idx_t j = i - 1; j >= 1; j--) bin[j] = bin[j] + bin[j - 1];
    }

    seq_t res = 0;
    for (idx_t j = k; j <= r; j++)
        res += bin[j] * B[j * w + k];

    mem_free(B);
    mem_free(fact);
    mem_free(bin);
    return res;
}
