/*
 * A196175  Positions of local minima in A001223.
 * https://oeis.org/A196175
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that A001223(m-1) > A001223(m) <
 *            A001223(m+1); computed by a sieve of primes (limit doubled as
 *            needed) and a scan of the prime gaps
 * Range:     u8 n <= 79, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a196175_pos = NULL;
static size_t a196175_cnt = 0;
static uint64_t a196175_lim = 0;

static void a196175_build(size_t need)
{
    uint64_t lim = a196175_lim ? a196175_lim : 4096;
    while (a196175_cnt < need) {
        if (a196175_lim) lim = a196175_lim * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) return;
        memset(comp, 0, (size_t)lim + 1);
        uint64_t i, j;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        size_t cap = 1024, cnt = 0;
        uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!arr) { free(comp); return; }
        uint64_t prev = 0, g1 = 0, g2 = 0; /* g2 = latest gap, g1 = one before */
        uint64_t k = 0;                    /* index of latest gap */
        for (i = 2; i <= lim; i++) {
            if (comp[i]) continue;
            if (prev) {
                uint64_t g3 = i - prev;
                k++;
                /* gaps: g1 = gap(k-2), g2 = gap(k-1), g3 = gap(k) */
                if (k >= 3 && g2 < g1 && g2 < g3) {
                    if (cnt == cap) {
                        cap *= 2;
                        uint64_t *t = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                        if (!t) { free(arr); free(comp); return; }
                        arr = t;
                    }
                    arr[cnt++] = k - 1;
                }
                g1 = g2;
                g2 = g3;
            }
            prev = i;
        }
        free(comp);
        free(a196175_pos);
        a196175_pos = arr;
        a196175_cnt = cnt;
        a196175_lim = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (a196175_cnt < (size_t)n) a196175_build((size_t)n);
    return (seq_t)a196175_pos[n - 1];
}
