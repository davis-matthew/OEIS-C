/*
 * A126887  a(n) = A005278(n)/2.
 * https://oeis.org/A126887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005278(n)/2, where A005278 = noncototients (k with x -
 *            phi(x) = k unsolvable), computed by a sieve
 * Range:     u8 n <= 48, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A126887_terms = NULL;
static uint64_t A126887_count = 0;
static uint64_t A126887_limit = 0;

static void A126887_build(uint64_t L) {
    uint64_t M = 2 * L;
    uint32_t *ph = (uint32_t *)malloc((size_t)(M + 1) * sizeof(uint32_t));
    unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
    uint64_t i, j;
    for (i = 0; i <= M; i++) ph[i] = (uint32_t)i;
    for (i = 2; i <= M; i++) {
        if (ph[i] == (uint32_t)i) {
            for (j = i; j <= M; j += i) ph[j] -= ph[j] / (uint32_t)i;
        }
    }
    for (i = 2; i <= M; i += 2) {
        uint64_t c = i - (uint64_t)ph[i];
        if (c <= L) mark[c] = 1;
    }
    free(ph);
    if (A126887_terms) free(A126887_terms);
    A126887_terms = (uint64_t *)malloc((size_t)(L / 2 + 2) * sizeof(uint64_t));
    A126887_count = 0;
    for (i = 2; i <= L; i += 2) {
        if (!mark[i]) A126887_terms[A126887_count++] = i;
    }
    free(mark);
    A126887_limit = L;
}

seq_t a(idx_t n) {
    if (A126887_limit == 0) A126887_build(1024);
    while (A126887_count < (uint64_t)n) A126887_build(A126887_limit * 2);
    return (seq_t)(A126887_terms[n - 1] / 2);
}
