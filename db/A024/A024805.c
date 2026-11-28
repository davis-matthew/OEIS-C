/*
 * A024805  Positions of primes in A004432.
 * https://oeis.org/A024805
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k such that A004432(k) is the n-th prime in
 *            A004432; computed by sieve (sums of 3 distinct nonzero squares,
 *            then primes), doubling the limit as needed
 * Range:     u8 n <= 45, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *A024805_pos = NULL;
static uint64_t A024805_cnt = 0;
static uint64_t A024805_lim = 0;

static void A024805_build(uint64_t L) {
    unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
    unsigned char *comp = (unsigned char *)calloc((size_t)(L + 1), 1);
    uint64_t x, y, z, v, idx = 0, c = 0;
    for (x = 1; x * x + (x + 1) * (x + 1) + (x + 2) * (x + 2) <= L; x++) {
        for (y = x + 1; x * x + y * y + (y + 1) * (y + 1) <= L; y++) {
            uint64_t base = x * x + y * y;
            for (z = y + 1; base + z * z <= L; z++) mark[base + z * z] = 1;
        }
    }
    for (v = 2; v * v <= L; v++) {
        if (!comp[v]) {
            uint64_t m;
            for (m = v * v; m <= L; m += v) comp[m] = 1;
        }
    }
    for (v = 0; v <= L; v++) if (mark[v] && v >= 2 && !comp[v]) c++;
    free(A024805_pos);
    A024805_pos = (uint64_t *)malloc((size_t)(c + 1) * sizeof(uint64_t));
    A024805_cnt = 0;
    for (v = 0; v <= L; v++) {
        if (mark[v]) {
            idx++;
            if (v >= 2 && !comp[v]) A024805_pos[A024805_cnt++] = idx;
        }
    }
    free(mark);
    free(comp);
    A024805_lim = L;
}

seq_t a(idx_t n) {
    if (A024805_pos == NULL || A024805_cnt < n) {
        uint64_t L = A024805_lim ? A024805_lim : 1024;
        if (L < 40 * (uint64_t)n) L = 40 * (uint64_t)n;
        A024805_build(L);
        while (A024805_cnt < n) {
            L *= 2;
            A024805_build(L);
        }
    }
    return (seq_t)A024805_pos[n - 1];
}
