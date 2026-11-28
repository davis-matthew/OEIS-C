/*
 * A118922  Primes for which the weight as defined in A117078 is 9 and the gap
 *          as defined in A001223 is 8.
 * https://oeis.org/A118922
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with nextprime(p)-p = 8 and p == 8 (mod 9)
 *            (weight 9 <=> 9 | p-8, as 9 is the smallest k > 8 that can
 *            divide p-8); computed by a doubling sieve
 * Range:     u8 n <= 1, u16 n <= 179, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A118922_terms = NULL;
static size_t A118922_cnt = 0;
static uint64_t A118922_lim = 0;

static void A118922_build(size_t need)
{
    uint64_t lim = A118922_lim ? A118922_lim : 65536;
    while (A118922_cnt < need) {
        if (A118922_lim) lim = A118922_lim * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) abort();
        memset(comp, 0, (size_t)lim + 1);
        uint64_t i, j;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        size_t cap = 16, cnt = 0;
        uint64_t *arr = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!arr) abort();
        uint64_t prev = 0;
        for (i = 2; i <= lim; i++) {
            if (comp[i]) continue;
            if (prev && i - prev == 8 && (prev + 1) % 9 == 0) {
                if (cnt == cap) {
                    cap *= 2;
                    arr = (uint64_t *)realloc(arr, cap * sizeof(uint64_t));
                    if (!arr) abort();
                }
                arr[cnt++] = prev;
            }
            prev = i;
        }
        free(comp);
        free(A118922_terms);
        A118922_terms = arr;
        A118922_cnt = cnt;
        A118922_lim = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A118922_cnt < (size_t)n) A118922_build((size_t)n);
    return (seq_t)A118922_terms[(size_t)n - 1];
}
