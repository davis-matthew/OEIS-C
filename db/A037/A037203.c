/*
 * A037203  Number of terms by which A001223 lags behind A037201.
 * https://oeis.org/A037203
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = #{ 2 <= i <= n+1 : A001223(i) = A001223(i-1) }, i.e. the
 *            number of repeated prime gaps among the first n+1 gaps (primes
 *            from a doubling sieve)
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a037203_rep = NULL;  /* a037203_rep[k] = #repeats among gaps 1..k+1 */
static size_t a037203_cnt = 0;
static uint64_t a037203_lim = 0;

static void a037203_build(size_t need)
{
    uint64_t lim = a037203_lim ? a037203_lim : 1024;
    while (a037203_cnt < need) {
        if (a037203_lim) lim = a037203_lim * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) abort();
        memset(comp, 0, (size_t)lim + 1);
        uint64_t i, j;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        size_t cnt = 0, cap = 64;
        uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!arr) abort();
        uint64_t prevp = 0, prevgap = 0, reps = 0;
        for (i = 2; i <= lim; i++) {
            if (comp[i]) continue;
            if (prevp) {
                uint64_t g = i - prevp;
                if (prevgap && g == prevgap) reps++;
                prevgap = g;
                if (cnt == cap) {
                    cap *= 2;
                    arr = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                    if (!arr) abort();
                }
                arr[cnt++] = reps;
            }
            prevp = i;
        }
        free(comp);
        free(a037203_rep);
        a037203_rep = arr;
        a037203_cnt = cnt;
        a037203_lim = lim;
    }
}

seq_t a(idx_t n)
{
    size_t need = (size_t)n + 1;
    if (a037203_cnt < need) a037203_build(need);
    return (seq_t)a037203_rep[n];
}
