/*
 * A135787  a(n) = A000404(n)^5.
 * https://oeis.org/A135787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000404(n)^5, where A000404 lists numbers that are the
 *            sum of 2 nonzero squares (computed by a sieve)
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 29, u64 n <= 1400,
 *            u128 n <= 1400, big any n
 * Validated: full, pass, 1400 terms through n = 1400 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A000404_terms = 0;
static idx_t A000404_count = 0;
static uint64_t A000404_limit = 0;

static void A000404_build(uint64_t L) {
    unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
    uint64_t i, j, k;
    idx_t cnt = 0;
    for (i = 1; 2 * i * i <= L; i++)
        for (j = i; i * i + j * j <= L; j++)
            mark[i * i + j * j] = 1;
    for (k = 2; k <= L; k++)
        if (mark[k]) cnt++;
    free(A000404_terms);
    A000404_terms = (uint64_t *)malloc((size_t)(cnt ? cnt : 1) * sizeof(uint64_t));
    cnt = 0;
    for (k = 2; k <= L; k++)
        if (mark[k]) A000404_terms[cnt++] = k;
    free(mark);
    A000404_count = cnt;
    A000404_limit = L;
}

static uint64_t A000404_a(idx_t n) {
    while (A000404_count < n) {
        uint64_t L = A000404_limit ? A000404_limit * 2 : 4096;
        A000404_build(L);
    }
    return A000404_terms[n - 1];
}

seq_t a(idx_t n) {
    seq_t x = (seq_t)A000404_a(n);
    seq_t r = x;
    r = (seq_t)(r * x);
    r = (seq_t)(r * x);
    r = (seq_t)(r * x);
    r = (seq_t)(r * x);
    return r;
}
