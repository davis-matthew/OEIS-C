/*
 * A048521  Primes expressible as the sum of an integer plus its digit sum.
 * https://oeis.org/A048521
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   the primes of the form k + digitsum(k), in increasing order:
 *            all k + digitsum(k) <= B (k <= B) are marked, then the primes
 *            among them are listed, B doubling until there are n
 * Range:     u8 n <= 46, u16 n <= 5954, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

/* Every term p = k + digitsum(k) <= B has k <= B, so marking k + digitsum(k)
   for all k <= B and keeping the primes gives every term up to B, in order.
   (k + digitsum(k) is not increasing in k: 90031 = 89993 + 38 comes before
   90023 = 90007 + 16 in k order, so terms cannot be collected as k runs.) */
static uint64_t *A048521_t = NULL;
static size_t A048521_len = 0;

static uint64_t A048521_ds(uint64_t k)
{
    uint64_t s = 0;
    while (k) { s += k % 10; k /= 10; }
    return s;
}

static void A048521_build(uint64_t B)
{
    unsigned char *mark = (unsigned char *)calloc(B + 1, 1);
    size_t cap = 1024, len = 0;
    uint64_t *t = (uint64_t *)malloc(cap * sizeof(uint64_t));
    uint64_t k, v;
    if (!mark || !t) exit(EXIT_FAILURE);
    for (k = 1; k <= B; k++) {
        v = k + A048521_ds(k);
        if (v <= B) mark[v] = 1;
    }
    for (v = 2; v <= B; v++)
        if (mark[v] && is_prime_u64(v)) {
            if (len == cap) {
                cap *= 2;
                t = (uint64_t *)realloc(t, cap * sizeof(uint64_t));
                if (!t) exit(EXIT_FAILURE);
            }
            t[len++] = v;
        }
    free(mark);
    free(A048521_t);
    A048521_t = t;
    A048521_len = len;
}

seq_t a(idx_t n)
{
    uint64_t B = 16 * (uint64_t)n + 64;
    if (n < 1) return (seq_t)0;
    while (A048521_len < (size_t)n) {
        A048521_build(B);
        B *= 2;
    }
    return (seq_t)A048521_t[n - 1];
}
