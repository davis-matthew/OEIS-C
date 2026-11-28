/*
 * A140299  a(n) = A100626(n+1)/A100626(n).
 * https://oeis.org/A140299
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 4^(prime(n+2) - prime(n+1)), i.e. 4^A001223(n+1)
 * Range:     u8 n <= 2, u16 n <= 22, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *g4_primes = NULL;
static size_t g4_count = 0;
static uint64_t g4_limit = 0;

static void g4_build(size_t need)
{
    uint64_t lim = g4_limit ? g4_limit : 1024;
    while (g4_count < need) {
        if (g4_limit) lim = g4_limit * 2;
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
        uint32_t *arr = (uint32_t *)malloc((cnt ? cnt : 1) * sizeof(uint32_t));
        if (!arr) { free(comp); return; }
        size_t k = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) arr[k++] = (uint32_t)i;
        free(comp);
        free(g4_primes);
        g4_primes = arr;
        g4_count = cnt;
        g4_limit = lim;
        if (!g4_limit) break;
    }
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 2;
    if (g4_count < need) g4_build(need);
    if (g4_count < need) return (seq_t)0;
    uint32_t gap = g4_primes[n + 1] - g4_primes[n];
    seq_t r = (seq_t)1;
    for (uint32_t i = 0; i < gap; i++) r = r * 4;
    return r;
}
