/*
 * A024968  Positions of even numbers in A003072.
 * https://oeis.org/A024968
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position k of the n-th even term in A003072 (numbers that
 *            are the sum of 3 positive cubes); computed by a sieve, doubling
 *            the limit as needed
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A024968_pos = NULL;
static size_t A024968_cnt = 0;
static uint64_t A024968_lim = 0;

static void A024968_build(uint64_t lim) {
    unsigned char *mark = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t x, y, z, i, idx = 0, cnt = 0;
    for (x = 1; 3 * x * x * x <= lim; x++) {
        uint64_t x3 = x * x * x;
        for (y = x; x3 + 2 * y * y * y <= lim; y++) {
            uint64_t s2 = x3 + y * y * y;
            for (z = y; ; z++) {
                uint64_t s = s2 + z * z * z;
                if (s > lim) break;
                mark[s] = 1;
            }
        }
    }
    for (i = 0; i <= lim; i += 2) if (mark[i]) cnt++;
    free(A024968_pos);
    A024968_pos = (uint64_t *)malloc((size_t)(cnt ? cnt : 1) * sizeof(uint64_t));
    A024968_cnt = 0;
    for (i = 0; i <= lim; i++) {
        if (mark[i]) {
            idx++;
            if ((i & 1) == 0) A024968_pos[A024968_cnt++] = idx;
        }
    }
    free(mark);
    A024968_lim = lim;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (A024968_cnt < n) {
        uint64_t lim = A024968_lim ? A024968_lim * 2 : 4096;
        A024968_build(lim);
    }
    return (seq_t)A024968_pos[n - 1];
}
