/*
 * A326133  Numbers n for which sigma(n) > A005187(n).
 * https://oeis.org/A326133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with sigma(k) > A005187(k) = 2k - (number of 1's
 *            in binary expansion of k); computed by a divisor-sum sieve
 * Range:     u8 n <= 61, u16 n <= 16260, u32 n <= 16260, u64 n <= 16260,
 *            u128 n <= 16260, big any n
 * Validated: full, pass, 16260 terms through n = 16260 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A326133_terms = NULL;
static uint64_t A326133_len = 0;
static uint64_t A326133_limit = 0;

static void A326133_sieve(uint64_t limit) {
    uint64_t *sig = (uint64_t *)calloc((size_t)limit + 1, sizeof(uint64_t));
    uint64_t i, j, cnt = 0;
    if (sig == NULL) return;
    for (i = 1; i <= limit; i++)
        for (j = i; j <= limit; j += i)
            sig[j] += i;
    free(A326133_terms);
    A326133_terms = (uint64_t *)malloc((size_t)(limit + 1) * sizeof(uint64_t));
    if (A326133_terms == NULL) { free(sig); A326133_len = 0; A326133_limit = 0; return; }
    for (i = 1; i <= limit; i++) {
        uint64_t pc = 0, x = i;
        while (x) { pc += x & 1; x >>= 1; }
        if (sig[i] > 2 * i - pc) A326133_terms[cnt++] = i;
    }
    A326133_len = cnt;
    A326133_limit = limit;
    free(sig);
}

seq_t a(idx_t n) {
    while (A326133_len < (uint64_t)n) {
        uint64_t want = (uint64_t)n * 8 + 2000;
        uint64_t lim = A326133_limit * 2;
        if (lim < want) lim = want;
        A326133_sieve(lim);
        if (A326133_limit != lim) return 0;
    }
    return (seq_t)A326133_terms[n - 1];
}
