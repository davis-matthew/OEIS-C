/*
 * A206421  Corresponding values of sigma(m) of numbers in A206036.
 * https://oeis.org/A206421
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sigma(A206036(n)); A206036 found by a sieve of sigma
 *            values, marking those m whose sigma value is shared by another
 *            number
 * Range:     u8 n <= 74, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *A206421_sig = NULL;
static uint32_t *A206421_terms = NULL;
static uint64_t A206421_cnt = 0;
static bool A206421_ready = false;

static void A206421_init(void)
{
    if (A206421_ready) return;
    A206421_ready = true;
    const uint32_t L = 2000000;
    uint32_t *sg = (uint32_t*)calloc((size_t)L + 1, sizeof(uint32_t));
    if (!sg) return;
    for (uint32_t i = 1; i <= L; i++)
        for (uint32_t j = i; j <= L; j += i)
            sg[j] += i;
    uint32_t mx = 0;
    for (uint32_t i = 1; i <= L; i++) if (sg[i] > mx) mx = sg[i];
    uint8_t *c = (uint8_t*)calloc((size_t)mx + 1, 1);
    uint32_t *t = (uint32_t*)calloc((size_t)L + 1, sizeof(uint32_t));
    if (!c || !t) { free(sg); free(c); free(t); return; }
    for (uint32_t i = 1; i <= L; i++)
        if (c[sg[i]] < 2) c[sg[i]]++;
    uint64_t k = 0;
    for (uint32_t i = 1; i <= L; i++)
        if (c[sg[i]] >= 2) t[k++] = i;
    free(c);
    A206421_sig = sg;
    A206421_terms = t;
    A206421_cnt = k;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A206421_init();
    if (n > A206421_cnt) return 0;
    return (seq_t)A206421_sig[A206421_terms[n - 1]];
}
