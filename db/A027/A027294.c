/*
 * A027294  Self-convolution of row n of array T given by A026022.
 * https://oeis.org/A027294
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..D} T(n,k)*T(n,D-k), the central coefficient of
 *            the square of row n of A026022, where T(n,k) = C(n,k) - C(n,k-4)
 *            (second term only for k>=4), D = n for n<=3, D = floor((n+3)/2)
 *            for n>=4
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 20, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t D = (n <= 3) ? n : (n + 3) / 2;
    seq_t *T = mem_new(seq_t, (size_t)D + 1);
    for (idx_t k = 0; k <= D; ++k) {
        seq_t v = binomial(n, k);
        if (k >= 4) v -= binomial(n, k - 4);
        T[k] = v;
    }
    seq_t s = 0;
    for (idx_t k = 0; k <= D; ++k) {
        s += T[k] * T[D - k];
    }
    mem_free(T);
    return s;
}
