/*
 * A127150  Where records occur in A004648.
 * https://oeis.org/A127150
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index k of the n-th record (strict new maximum) of
 *            A004648(k) = prime(k) mod k; found by sieving primes and
 *            scanning
 * Range:     u8 n <= 55, u16 n <= 4367, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *rec_list = NULL;
static uint64_t rec_count = 0;
static uint64_t sieve_limit = 0;

static void A127150_extend(void) {
    uint64_t limit = sieve_limit ? sieve_limit * 2 : 1000000;
    unsigned char *s = (unsigned char *)malloc(limit + 1);
    memset(s, 1, limit + 1);
    s[0] = 0; s[1] = 0;
    for (uint64_t i = 2; i * i <= limit; i++) {
        if (s[i]) {
            for (uint64_t j = i * i; j <= limit; j += i) s[j] = 0;
        }
    }
    /* count primes to size the list */
    uint64_t cap = 0;
    for (uint64_t i = 2; i <= limit; i++) if (s[i]) cap++;
    free(rec_list);
    rec_list = (uint64_t *)malloc((cap + 1) * sizeof(uint64_t));
    rec_count = 0;
    int64_t best = -1;
    uint64_t k = 0;
    for (uint64_t p = 2; p <= limit; p++) {
        if (!s[p]) continue;
        k++;
        int64_t r = (int64_t)(p % k);
        if (r > best) {
            best = r;
            rec_list[rec_count++] = k;
        }
    }
    free(s);
    sieve_limit = limit;
}

seq_t a(idx_t n) {
    while (rec_count < n) A127150_extend();
    return (seq_t)rec_list[n - 1];
}
