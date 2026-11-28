/*
 * A024797  Positions of primes in A000408.
 * https://oeis.org/A024797
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th prime term in A000408 (numbers that
 *            are sums of three nonzero squares); computed by a sieve,
 *            doubling the limit until n terms are found
 * Range:     u8 n <= 46, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *p797_pos = 0;
static uint64_t p797_cnt = 0;

static void p797_build(uint64_t M) {
    unsigned char *mark = (unsigned char *)calloc((size_t)M + 1, 1);
    unsigned char *comp = (unsigned char *)calloc((size_t)M + 1, 1);
    uint64_t x, y, z, k, j, idx = 0, c = 0;
    for (x = 1; 3 * x * x <= M; x++) {
        for (y = x; x * x + 2 * y * y <= M; y++) {
            uint64_t s = x * x + y * y;
            for (z = y; s + z * z <= M; z++)
                mark[s + z * z] = 1;
        }
    }
    for (k = 2; k * k <= M; k++) {
        if (!comp[k]) {
            for (j = k * k; j <= M; j += k) comp[j] = 1;
        }
    }
    for (k = 1; k <= M; k++) if (mark[k] && k >= 2 && !comp[k]) c++;
    free(p797_pos);
    p797_pos = (uint64_t *)malloc((size_t)(c ? c : 1) * sizeof(uint64_t));
    c = 0;
    for (k = 1; k <= M; k++) {
        if (mark[k]) {
            idx++;
            if (k >= 2 && !comp[k]) p797_pos[c++] = idx;
        }
    }
    p797_cnt = c;
    free(mark);
    free(comp);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (p797_cnt < n) {
        uint64_t M = 30 * (uint64_t)n + 100;
        p797_build(M);
        while (p797_cnt < n) {
            M *= 2;
            p797_build(M);
        }
    }
    return (seq_t)p797_pos[n - 1];
}
