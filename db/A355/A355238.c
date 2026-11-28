/*
 * A355238  First occurrence of difference n between two consecutive terms of
 *          A000404. a(n) gives the upper term. The lower term is A355237.
 * https://oeis.org/A355238
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A355237(n) + n; found by a sieve of sums of two nonzero
 *            squares (doubling limit), recording the first gap of each size n
 * Range:     u8 n <= 8, u16 n <= 21, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a355238_first = 0;
static uint64_t a355238_D = 0;
static uint64_t a355238_limit = 0;

static void a355238_build(uint64_t L, uint64_t D) {
    unsigned char *bits = (unsigned char *)calloc((size_t)(L / 8 + 2), 1);
    uint64_t i, j, k, prev = 0;
    free(a355238_first);
    a355238_first = (uint64_t *)calloc((size_t)D + 1, sizeof(uint64_t));
    for (i = 1; 2 * i * i <= L; i++)
        for (j = i; i * i + j * j <= L; j++) {
            uint64_t s = i * i + j * j;
            bits[s >> 3] |= (unsigned char)(1u << (s & 7));
        }
    for (k = 2; k <= L; k++) {
        if (bits[k >> 3] & (1u << (k & 7))) {
            if (prev) {
                uint64_t d = k - prev;
                if (d <= D && a355238_first[d] == 0) a355238_first[d] = prev;
            }
            prev = k;
        }
    }
    free(bits);
    a355238_limit = L;
    a355238_D = D;
}

seq_t a(idx_t n) {
    uint64_t D = a355238_D;
    uint64_t L = a355238_limit ? a355238_limit : 65536;
    if ((uint64_t)n > D) {
        D = (uint64_t)n < 64 ? 64 : (uint64_t)n;
        a355238_build(L, D);
    }
    while (a355238_first[n] == 0) {
        L *= 2;
        a355238_build(L, a355238_D);
    }
    return (seq_t)a355238_first[n] + (seq_t)n;
}
