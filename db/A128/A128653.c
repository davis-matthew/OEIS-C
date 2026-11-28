/*
 * A128653  Primes occurring in A084704 exactly twice.
 * https://oeis.org/A128653
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime q such that q = A084704(k) for exactly two k;
 *            A084704(k) = smallest prime q > prime(k) with (q+prime(k))/2
 *            prime. Computed by sieve + search with doubling limit
 * Range:     u8 n <= 10, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint32_t *A128653_res = NULL;
static size_t A128653_cnt = 0;

static void A128653_build(uint32_t L)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    unsigned char *c = (unsigned char *)calloc((size_t)L + 1, 1);
    if (!comp || !c) abort();
    comp[0] = 1; comp[1] = 1;
    for (uint64_t i = 2; i * i <= L; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
    for (uint32_t p = 3; p <= L; p += 2) {
        if (comp[p]) continue;
        for (uint32_t q = p + 2; q <= L; q += 2) {
            if (comp[q]) continue;
            if (!comp[(p + q) / 2]) {
                if (c[q] < 3) c[q]++;
                break;
            }
        }
    }
    size_t k = 0;
    for (uint32_t v = 3; v <= L; v++) if (c[v] == 2) k++;
    free(A128653_res);
    A128653_res = (uint32_t *)malloc((k + 1) * sizeof(uint32_t));
    if (!A128653_res) abort();
    A128653_cnt = 0;
    for (uint32_t v = 3; v <= L; v++) if (c[v] == 2) A128653_res[A128653_cnt++] = v;
    free(comp);
    free(c);
}

seq_t a(idx_t n)
{
    static uint32_t L = 0;
    if (n < 1) return 0;
    while (A128653_cnt < (size_t)n) {
        L = (L == 0) ? 4096u : L * 2u;
        A128653_build(L);
    }
    return (seq_t)A128653_res[(size_t)n - 1];
}
