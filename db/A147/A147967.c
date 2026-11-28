/*
 * A147967  a(n) = n*(A001223(n)-1) = n*A046933(n).
 * https://oeis.org/A147967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n*(prime(n+1) - prime(n) - 1) = n*(A001223(n)-1); primes
 *            from a sieve of Eratosthenes
 * Range:     u8 n <= 29, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a147967_primes = NULL;
static size_t a147967_count = 0;
static uint64_t a147967_limit = 0;

static void a147967_build(size_t need)
{
    uint64_t lim = a147967_limit ? a147967_limit : 1024;
    while (a147967_count < need) {
        if (a147967_limit) lim = a147967_limit * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) return;
        memset(comp, 0, (size_t)lim + 1);
        size_t cnt = 0;
        uint64_t i, j;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                if (i * i <= lim)
                    for (j = i * i; j <= lim; j += i) comp[j] = 1;
            }
        }
        uint64_t *arr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!arr) { free(comp); return; }
        size_t k = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) arr[k++] = i;
        free(comp);
        free(a147967_primes);
        a147967_primes = arr;
        a147967_count = cnt;
        a147967_limit = lim;
        /* loop ends via condition; keep doubling base consistent */
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t need = (size_t)n + 1;
    if (a147967_count < need) a147967_build(need);
    uint64_t gap = a147967_primes[n] - a147967_primes[n - 1];
    return (seq_t)n * (seq_t)(gap - 1);
}
