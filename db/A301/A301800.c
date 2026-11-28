/*
 * A301800  Expansion of Product_{k>=1} (1 + x^k)^A000593(k).
 * https://oeis.org/A301800
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] Product_{k>=1} (1 + x^k)^A000593(k), expanded
 *            factor by factor with (1+x^k)^c = Sum_j binomial(c,j) x^(j*k)
 * Range:     u8 n <= 11, u16 n <= 25, u32 n <= 60, u64 n <= 154,
 *            u128 n <= 408, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

static seq_t A000593_a(idx_t n) {
    idx_t m = n;
    while ((m & 1) == 0) {
        m >>= 1;
    }
    seq_t result = 0;
    for (idx_t d = 1; d <= m; ++d) {
        if (m % d == 0) {
            result += (seq_t)d;
            idx_t complement = m / d;
            if (d < complement) {
                result += (seq_t)complement;
            }
        }
        if (d > m / d) break;
    }
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *f = mem_new(seq_t, N + 1);
    seq_t *bin = mem_new(seq_t, N + 1);
    f[0] = (seq_t)1;
    for (size_t k = 1; k <= N; k++) {
        seq_t c = A000593_a((idx_t)k);
        size_t J = N / k;
        /* bin[j] = binomial(c, j), computed exactly without overflow beyond result */
        bin[0] = (seq_t)1;
        size_t jmax = 0;
        for (size_t j = 1; j <= J; j++) {
            if ((seq_t)j > c) break;
            seq_t prev = bin[j - 1];
            seq_t jj = (seq_t)j;
            seq_t g = gcd(prev, jj);
            seq_t num = c - (seq_t)(j - 1);
            bin[j] = (prev / g) * (num / (jj / g));
            jmax = j;
        }
        /* in-place multiply f by (1+x^k)^c, descending */
        for (size_t m = N; m >= k; m--) {
            seq_t s = f[m];
            size_t jl = m / k;
            if (jl > jmax) jl = jmax;
            for (size_t j = 1; j <= jl; j++)
                s += bin[j] * f[m - j * k];
            f[m] = s;
            if (m == k) break;
        }
    }
    seq_t r = f[N];
    mem_free(f);
    mem_free(bin);
    return r;
}
