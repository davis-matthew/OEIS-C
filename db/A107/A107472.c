/*
 * A107472  Composite numbers in sequence A107323.
 * https://oeis.org/A107472
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th composite among the values of A107323 (twin-partner
 *            6m+-1 of each prime p>=5); computed by sieve
 * Range:     u8 n <= 20, u16 n <= 4822, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A107472_res = NULL;
static uint64_t A107472_cnt = 0;

static void A107472_build(uint64_t L)
{
    unsigned char *c = (unsigned char*)calloc((size_t)L + 3, 1); /* c[i]=1 if composite */
    uint64_t i, j, k = 0;
    if (!c) abort();
    c[0] = c[1] = 1;
    for (i = 2; i * i <= L + 2; i++)
        if (!c[i])
            for (j = i * i; j <= L + 2; j += i) c[j] = 1;
    free(A107472_res);
    A107472_res = (uint64_t*)malloc(sizeof(uint64_t) * ((size_t)L / 2 + 4));
    if (!A107472_res) abort();
    for (i = 5; i <= L; i++) {
        if (c[i]) continue;
        uint64_t q;
        if (i % 6 == 5) q = i + 2;
        else q = i - 2;
        if (c[q]) A107472_res[k++] = q;
    }
    A107472_cnt = k;
    free(c);
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n < 1) return 0;
    if (L == 0) L = 1024;
    while (A107472_cnt < (uint64_t)n || A107472_res == NULL) {
        if (A107472_res != NULL) L *= 2;
        A107472_build(L);
    }
    return (seq_t)A107472_res[n - 1];
}
