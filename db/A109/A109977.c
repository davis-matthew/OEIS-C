/*
 * A109977  Inverse of number-theoretic triangle A109974.
 * https://oeis.org/A109977
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   a(n) = T^{-1}(r,c), where T(r,k) = sigma_k(r-k+1) (0<=k<=r) is
 *            the lower-triangular matrix A109974, r(r+1)/2 <= n <
 *            (r+1)(r+2)/2, c = n - r(r+1)/2; solved by forward substitution
 * Range:     i8 n <= 14, i16 n <= 20, i32 n <= 44, i64 n <= 46, i128 n <= 46,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A109977_sigma_pow(idx_t m, idx_t k) {
    seq_t s = 0;
    for (idx_t d = 1; d <= m; d++) {
        if (m % d == 0) {
            seq_t p = 1;
            for (idx_t j = 0; j < k; j++) p *= (seq_t)d;
            s += p;
        }
    }
    return s;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t c = n - r * (r + 1) / 2;
    seq_t *v = mem_new(seq_t, (size_t)r + 1);
    v[c] = 1;
    for (idx_t i = c + 1; i <= r; i++) {
        seq_t s = 0;
        for (idx_t k = c; k < i; k++) {
            s += A109977_sigma_pow(i - k + 1, k) * v[k];
        }
        v[i] = -s;
    }
    seq_t res = v[r];
    mem_free(v);
    return res;
}
