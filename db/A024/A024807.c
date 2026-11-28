/*
 * A024807  Positions of odd numbers in A004432.
 * https://oeis.org/A024807
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position k of the n-th odd term in A004432 (sums of 3
 *            distinct nonzero squares); computed by a sieve, doubling the
 *            limit as needed
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static uint64_t *A024807_pos = NULL;
static uint64_t A024807_cnt = 0;
static uint64_t A024807_limit = 0;

static void A024807_build(uint64_t L) {
    unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
    uint64_t x, y, z, v, idx = 0, cnt = 0;
    for (x = 1; x * x + (x + 1) * (x + 1) + (x + 2) * (x + 2) <= L; x++) {
        for (y = x + 1; x * x + y * y + (y + 1) * (y + 1) <= L; y++) {
            uint64_t base = x * x + y * y;
            for (z = y + 1; base + z * z <= L; z++) {
                mark[base + z * z] = 1;
            }
        }
    }
    for (v = 0; v <= L; v++) if (mark[v] && (v & 1)) cnt++;
    free(A024807_pos);
    A024807_pos = (uint64_t *)malloc((size_t)(cnt + 1) * sizeof(uint64_t));
    A024807_cnt = 0;
    for (v = 0; v <= L; v++) {
        if (mark[v]) {
            idx++;
            if (v & 1) A024807_pos[A024807_cnt++] = idx;
        }
    }
    free(mark);
    A024807_limit = L;
}

seq_t a(idx_t n) {
    if (A024807_pos == NULL || A024807_cnt < n) {
        uint64_t L = A024807_limit ? A024807_limit : 64;
        if (L < 4 * (uint64_t)n + 64) L = 4 * (uint64_t)n + 64;
        A024807_build(L);
        while (A024807_cnt < n) {
            L *= 2;
            A024807_build(L);
        }
    }
    return (seq_t)A024807_pos[n - 1];
}
