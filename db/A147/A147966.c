/*
 * A147966  a(n) = n+(A001223(n)-1) = n+A046933(n).
 * https://oeis.org/A147966
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n + A001223(n) - 1 = n + prime(n+1) - prime(n) - 1
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a147966_primes = NULL;
static size_t a147966_count = 0;
static uint64_t a147966_limit = 0;

static void a147966_build(size_t need)
{
    uint64_t lim = a147966_limit ? a147966_limit : 1024;
    while (a147966_count < need) {
        if (a147966_limit) lim = a147966_limit * 2;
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
        free(a147966_primes);
        a147966_primes = arr;
        a147966_count = cnt;
        a147966_limit = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t need = (size_t)n + 1;
    if (a147966_count < need) a147966_build(need);
    uint64_t gap = a147966_primes[n] - a147966_primes[n - 1];
    return (seq_t)n + (seq_t)(gap - 1);
}
