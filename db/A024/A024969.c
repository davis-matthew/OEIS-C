/*
 * A024969  Positions of odd numbers in A003072.
 * https://oeis.org/A024969
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve -- mark all sums of 3 positive cubes up to a doubling
 *            limit; a(n) = index k of the n-th odd term of A003072
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t *A024969_pos = NULL;
static size_t A024969_cnt = 0;
static uint64_t A024969_lim = 0;

static void A024969_build(uint64_t lim) {
    unsigned char *mark = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t x, y, z, i, idx = 0, odd = 0;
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
    for (i = 0; i <= lim; i++) if (mark[i] && (i & 1)) odd++;
    free(A024969_pos);
    A024969_pos = (uint64_t *)malloc((size_t)(odd ? odd : 1) * sizeof(uint64_t));
    A024969_cnt = 0;
    for (i = 0; i <= lim; i++) {
        if (mark[i]) {
            idx++;
            if (i & 1) A024969_pos[A024969_cnt++] = idx;
        }
    }
    free(mark);
    A024969_lim = lim;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (A024969_cnt < n) {
        uint64_t lim = A024969_lim ? A024969_lim * 2 : 4096;
        A024969_build(lim);
    }
    return (seq_t)A024969_pos[n - 1];
}
