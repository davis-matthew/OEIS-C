/*
 * A079697  Odd part of A005277(n).
 * https://oeis.org/A079697
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000265(A005277(n)); A005277 found by sieve search
 *            (nontotients), then odd part taken
 * Range:     u8 n <= 94, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint32_t *A005277_list = NULL;
static uint64_t A005277_count = 0;
static uint64_t A005277_bound = 0;

static void A005277_build(uint64_t bound) {
    uint64_t lim = 8 * bound;
    uint32_t *phi = (uint32_t *)malloc((lim + 1) * sizeof(uint32_t));
    uint8_t *seen = (uint8_t *)calloc(bound + 1, 1);
    uint64_t i, j, k;
    for (i = 0; i <= lim; i++) phi[i] = (uint32_t)i;
    for (i = 2; i <= lim; i++) {
        if (phi[i] == i) {
            for (j = i; j <= lim; j += i) phi[j] -= phi[j] / (uint32_t)i;
        }
    }
    for (i = 1; i <= lim; i++) {
        if (phi[i] <= bound) seen[phi[i]] = 1;
    }
    free(phi);
    free(A005277_list);
    A005277_list = (uint32_t *)malloc((bound / 2 + 1) * sizeof(uint32_t));
    A005277_count = 0;
    for (k = 2; k <= bound; k += 2) {
        if (!seen[k]) A005277_list[A005277_count++] = (uint32_t)k;
    }
    free(seen);
    A005277_bound = bound;
}

static uint64_t A005277_a(uint64_t n) {
    uint64_t bound;
    bound = A005277_bound ? A005277_bound : 4096;
    while (A005277_count < n) {
        if (A005277_bound >= bound) bound *= 2;
        A005277_build(bound);
    }
    return (uint64_t)A005277_list[n - 1];
}

seq_t a(idx_t n) {
    uint64_t v;
    if (n == 0) return (seq_t)0;
    v = A005277_a((uint64_t)n);
    while ((v & 1) == 0) v >>= 1;
    return (seq_t)v;
}
