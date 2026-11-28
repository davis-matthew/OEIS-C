/*
 * A099065  Euler transform of A000960.
 * https://oeis.org/A099065
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   Euler transform of A000960 (c(1)=1, c(2)=3, c(3)=7, ...):
 *            b(0)=1, b(m) = (1/m) * Sum_{k=1..m} (Sum_{d|k} d*c(d)) * b(m-k);
 *            a(n) = b(n+1)
 * Range:     u8 n <= 3, u16 n <= 9, u32 n <= 23, u64 n <= 31, u128 n <= 31,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 31 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A000960_a(idx_t n) {
    seq_t result = (seq_t)n * (seq_t)n;
    for (seq_t divisor = (seq_t)n - 1; divisor > 0; divisor--) {
        seq_t quotient = result / divisor;
        if (result % divisor == 0) {
            quotient--;
        }
        result = quotient * divisor;
    }
    return result;
}

seq_t a(idx_t n) {
    size_t N = (size_t)n + 1;
    seq_t *p = mem_new(seq_t, N + 1);
    seq_t *b = mem_new(seq_t, N + 1);
    for (size_t d = 1; d <= N; d++) {
        seq_t t = (seq_t)d * A000960_a((idx_t)d);
        for (size_t m = d; m <= N; m += d) {
            p[m] += t;
        }
    }
    b[0] = 1;
    for (size_t m = 1; m <= N; m++) {
        seq_t s = 0;
        for (size_t k = 1; k <= m; k++) {
            s += p[k] * b[m - k];
        }
        b[m] = s / (seq_t)m;
    }
    seq_t r = b[N];
    mem_free(p);
    mem_free(b);
    return r;
}
