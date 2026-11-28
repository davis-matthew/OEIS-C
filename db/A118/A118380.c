/*
 * A118380  Primes for which the weight as defined in A117078 is 15 and the
 *          gap as defined in A001223 is 14.
 * https://oeis.org/A118380
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with p mod 15 = 14 whose next prime is p+14
 *            (weight 15 means smallest k with p mod k = 14 is 15, i.e. 15 |
 *            p-14); computed by a doubling sieve of Eratosthenes
 * Range:     u8 none, u16 n <= 96, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a118380_terms = NULL;
static size_t a118380_cnt = 0;
static uint64_t a118380_lim = 0;

static void a118380_build(size_t need)
{
    uint64_t lim = a118380_lim ? a118380_lim : 65536;
    while (a118380_cnt < need) {
        if (a118380_lim) lim = a118380_lim * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) return;
        memset(comp, 0, (size_t)lim + 1);
        uint64_t i, j;
        for (i = 2; i * i <= lim; i++) {
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        }
        size_t cap = 64, k = 0;
        uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!arr) { free(comp); return; }
        uint64_t prev = 0;
        for (i = 2; i <= lim; i++) {
            if (comp[i]) continue;
            if (prev && i - prev == 14 && prev % 15 == 14) {
                if (k == cap) {
                    cap *= 2;
                    uint64_t *t = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                    if (!t) { free(arr); free(comp); return; }
                    arr = t;
                }
                arr[k++] = prev;
            }
            prev = i;
        }
        free(comp);
        free(a118380_terms);
        a118380_terms = arr;
        a118380_cnt = k;
        a118380_lim = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (a118380_cnt < (size_t)n) a118380_build((size_t)n);
    return (seq_t)a118380_terms[n - 1];
}
