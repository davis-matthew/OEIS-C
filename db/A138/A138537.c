/*
 * A138537  Primes p_n for which A140141(n) = 2p_n, where p_n = n-th prime
 *          (A000040).
 * https://oeis.org/A138537
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sieve search -- a prime p > 2 is a term when no composite m < 2p
 *            has phi(m) = p-1. Since phi(2p) = p-1, this is the same as
 *            A140141(n) = 2p. p = 2 is excluded because A140141(1) = 2, which
 *            is not 4
 * Range:     u8 n <= 31, u16 n <= 4552, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A138537_terms = NULL;
static size_t A138537_cnt = 0;
static uint64_t A138537_L = 0;

static void A138537_build(uint64_t L)
{
    uint64_t N = 2 * L;
    uint32_t *phi = (uint32_t *)calloc((size_t)(N + 1), sizeof(uint32_t));
    unsigned char *bad = (unsigned char *)calloc((size_t)(L + 1), 1);
    uint32_t *pr = (uint32_t *)malloc((size_t)(N / 2 + 100) * sizeof(uint32_t));
    uint32_t *res;
    size_t pc = 0, rc = 0, j;
    uint64_t i;
    if (!phi || !bad || !pr) abort();
    for (i = 2; i <= N; i++) {
        if (phi[i] == 0) {
            phi[i] = (uint32_t)(i - 1);
            pr[pc++] = (uint32_t)i;
        }
        for (j = 0; j < pc; j++) {
            uint64_t p = pr[j];
            uint64_t m = i * p;
            uint64_t q;
            if (m > N) break;
            if (i % p == 0) {
                phi[m] = phi[i] * (uint32_t)p;
            } else {
                phi[m] = phi[i] * (uint32_t)(p - 1);
            }
            q = (uint64_t)phi[m] + 1;
            if (q <= L && m < 2 * q) bad[q] = 1;
            if (i % p == 0) break;
        }
    }
    res = (uint32_t *)malloc((size_t)(pc + 1) * sizeof(uint32_t));
    if (!res) abort();
    for (j = 0; j < pc; j++) {
        if (pr[j] > L) break;
        if (pr[j] == 2) continue;
        if (!bad[pr[j]]) res[rc++] = pr[j];
    }
    free(phi);
    free(bad);
    free(pr);
    free(A138537_terms);
    A138537_terms = res;
    A138537_cnt = rc;
    A138537_L = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while ((idx_t)A138537_cnt < n) {
        uint64_t L = A138537_L == 0 ? 65536 : A138537_L * 2;
        A138537_build(L);
    }
    return (seq_t)A138537_terms[(size_t)(n - 1)];
}
