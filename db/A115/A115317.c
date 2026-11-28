/*
 * A115317  a(n) = A115316(A115316(n)).
 * https://oeis.org/A115317
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A115316(A115316(n)), where A115316 has primes at indices
 *            k == 2 (mod 3) and non-primes (1 included) in increasing order
 *            elsewhere
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

static uint64_t *c115317_cache = NULL;
static uint64_t c115317_len = 0;

static void c115317_ensure(uint64_t n)
{
    if (n <= c115317_len) return;
    uint64_t cap = c115317_len ? c115317_len : 64;
    while (cap < n) cap *= 2;
    uint64_t L = 4 * cap + 100;
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    uint64_t *arr = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)cap);
    if (!comp || !arr) abort();
    for (uint64_t i = 2; i * i <= L; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
    uint64_t p = 2, c = 1;
    for (uint64_t i = 1; i <= cap; ++i) {
        if (i % 3 == 2) {
            while (comp[p]) ++p;
            arr[i - 1] = p++;
        } else {
            while (c >= 2 && !comp[c]) ++c;
            arr[i - 1] = c++;
        }
    }
    free(comp);
    free(c115317_cache);
    c115317_cache = arr;
    c115317_len = cap;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    c115317_ensure((uint64_t)n);
    uint64_t m = c115317_cache[n - 1];
    c115317_ensure(m);
    return (seq_t)c115317_cache[m - 1];
}
