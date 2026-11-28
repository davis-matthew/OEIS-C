/*
 * A024799  Positions of odd numbers in A000408.
 * https://oeis.org/A024799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th odd term in A000408 (sums of three
 *            nonzero squares); computed by a sieve that is doubled until
 *            enough terms are found
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A024799_pos = 0;
static uint64_t A024799_count = 0;

static void A024799_build(uint64_t M) {
    unsigned char *mark = (unsigned char *)calloc((size_t)M + 1, 1);
    uint64_t x, y, z, k, idx = 0, cnt = 0;
    for (x = 1; 3 * x * x <= M; x++) {
        for (y = x; x * x + 2 * y * y <= M; y++) {
            uint64_t s = x * x + y * y;
            for (z = y; s + z * z <= M; z++)
                mark[s + z * z] = 1;
        }
    }
    for (k = 1; k <= M; k++) if (mark[k] && (k & 1)) cnt++;
    free(A024799_pos);
    A024799_pos = (uint64_t *)malloc((size_t)(cnt ? cnt : 1) * sizeof(uint64_t));
    cnt = 0;
    for (k = 1; k <= M; k++) {
        if (mark[k]) {
            idx++;
            if (k & 1) A024799_pos[cnt++] = idx;
        }
    }
    A024799_count = cnt;
    free(mark);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (A024799_count < n) {
        uint64_t M = 4 * (uint64_t)n + 64;
        A024799_build(M);
        while (A024799_count < n) {
            M *= 2;
            A024799_build(M);
        }
    }
    return (seq_t)A024799_pos[n - 1];
}
