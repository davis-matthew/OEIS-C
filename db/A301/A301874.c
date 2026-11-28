/*
 * A301874  Expansion of Product_{k>=1} (1 + x^k)^A007437(k).
 * https://oeis.org/A301874
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. Product_{k>=1} (1 + x^k)^A007437(k), A007437(k) = Sum_{d|k}
 *            d*(d+1)/2; computed by multiplying in each factor sum_j
 *            binomial(e_k,j)*x^(k*j)
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 31, u64 n <= 73, u128 n <= 179,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/gcd.h"

static seq_t A007437_a(idx_t n) {
    seq_t result = 0;
    for (idx_t i = 1; i * i <= n; i++) {
        if (n % i == 0) {
            seq_t d = (seq_t)i;
            result += d * (d + 1) / 2;
            if (i != n / i) {
                seq_t dj = (seq_t)(n / i);
                result += dj * (dj + 1) / 2;
            }
        }
    }
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t N = (size_t)n;
    seq_t *p = mem_new(seq_t, N + 1);
    seq_t *C = mem_new(seq_t, N + 1);
    p[0] = (seq_t)1;
    for (size_t k = 1; k <= N; k++) {
        seq_t e = A007437_a((idx_t)k);
        size_t J = N / k;
        /* binomial(e, j) for j = 0..J, exact without overflow beyond its value */
        C[0] = (seq_t)1;
        size_t jmax = 0;
        for (size_t j = 1; j <= J; j++) {
            if ((seq_t)j > e) break;
            seq_t prev = C[j - 1];
            seq_t jj = (seq_t)j;
            seq_t g = gcd(prev, jj);
            seq_t num = e - (seq_t)(j - 1);
            C[j] = (prev / g) * (num / (jj / g));
            jmax = j;
        }
        for (size_t m = N; ; m--) {
            seq_t s = p[m];
            size_t lim = m / k;
            if (lim > jmax) lim = jmax;
            for (size_t j = 1; j <= lim; j++) s += C[j] * p[m - k * j];
            p[m] = s;
            if (m == 0) break;
        }
    }
    seq_t res = p[N];
    mem_free(p);
    mem_free(C);
    return res;
}
