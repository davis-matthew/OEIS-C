/*
 * A024798  Positions of even numbers in A000408.
 * https://oeis.org/A024798
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (index) of the n-th even term of A000408
 *            (numbers that are a sum of three nonzero squares); computed by a
 *            sieve, doubling the limit until n such positions are found
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A024798_pos = 0;
static uint64_t A024798_count = 0;

static void A024798_build(uint64_t M) {
    unsigned char *mark = (unsigned char *)calloc((size_t)M + 1, 1);
    uint64_t x, y, z, cnt = 0, k, idx = 0;
    for (x = 1; 3 * x * x <= M; x++) {
        for (y = x; x * x + 2 * y * y <= M; y++) {
            uint64_t s = x * x + y * y;
            for (z = y; s + z * z <= M; z++)
                mark[s + z * z] = 1;
        }
    }
    for (k = 1; k <= M; k++) if (mark[k] && (k % 2 == 0)) cnt++;
    free(A024798_pos);
    A024798_pos = (uint64_t *)malloc((size_t)(cnt ? cnt : 1) * sizeof(uint64_t));
    cnt = 0;
    for (k = 1; k <= M; k++) {
        if (mark[k]) {
            idx++;
            if (k % 2 == 0) A024798_pos[cnt++] = idx;
        }
    }
    A024798_count = cnt;
    free(mark);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (A024798_count < n) {
        uint64_t M = 4 * (uint64_t)n + 64;
        A024798_build(M);
        while (A024798_count < n) {
            M *= 2;
            A024798_build(M);
        }
    }
    return (seq_t)A024798_pos[n - 1];
}
