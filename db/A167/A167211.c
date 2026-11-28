/*
 * A167211  Numbers k such that number of perfect partitions of k-1 divides k.
 * https://oeis.org/A167211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that H(k) | k, where H(k) = A002033(k-1) =
 *            number of ordered factorizations of k (H(1)=1, H(m) = Sum_{d|m,
 *            d>1} H(m/d)); computed by a doubling sieve search
 * Range:     u8 n <= 92, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *terms_cache = NULL;
static uint64_t terms_count = 0;
static uint64_t terms_limit = 0;

static void A167211_rebuild(uint64_t limit) {
    uint64_t *H = (uint64_t *)calloc((size_t)(limit + 1), sizeof(uint64_t));
    uint64_t i, d, k, cnt = 0;
    if (!H) return;
    H[1] = 1;
    for (i = 1; i <= limit; i++) {
        uint64_t h = H[i];
        for (d = 2; i * d <= limit; d++) H[i * d] += h;
    }
    for (k = 1; k <= limit; k++)
        if (H[k] != 0 && k % H[k] == 0) cnt++;
    free(terms_cache);
    terms_cache = (uint64_t *)malloc((size_t)(cnt + 1) * sizeof(uint64_t));
    if (!terms_cache) { free(H); terms_count = 0; terms_limit = 0; return; }
    cnt = 0;
    for (k = 1; k <= limit; k++)
        if (H[k] != 0 && k % H[k] == 0) terms_cache[cnt++] = k;
    terms_count = cnt;
    terms_limit = limit;
    free(H);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    while (terms_count < (uint64_t)n) {
        uint64_t lim = terms_limit ? terms_limit * 2 : 65536;
        A167211_rebuild(lim);
        if (terms_limit != lim) return 0;
    }
    return (seq_t)terms_cache[n - 1];
}
