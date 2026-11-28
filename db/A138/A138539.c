/*
 * A138539  Primes p_n for which A140141(n) < 2p_n, where p_n = n-th prime
 *          (A000040).
 * https://oeis.org/A138539
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with no composite k < 2p having phi(k) = p-1
 *            failing, i.e. primes p (plus 2) whose smallest composite k with
 *            phi(k)=p-1 is < 2p; computed by a totient sieve, doubling the
 *            limit until n terms are found
 * Range:     u8 n <= 23, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A138539_terms = NULL;
static size_t A138539_cnt = 0;

static void A138539_build(idx_t n)
{
    uint64_t L = 1ULL << 14;
    while (A138539_cnt < (size_t)n) {
        uint64_t N = 2 * L, i, k;
        size_t j, pc = 0, tc = 0;
        uint32_t *phi = (uint32_t *)calloc((size_t)N + 1, sizeof(uint32_t));
        unsigned char *comp = (unsigned char *)calloc((size_t)N + 1, 1);
        unsigned char *good = (unsigned char *)calloc((size_t)L + 1, 1);
        uint32_t *pr = (uint32_t *)malloc(((size_t)N / 2 + 2) * sizeof(uint32_t));
        uint32_t *terms;
        if (!phi || !comp || !good || !pr) abort();
        for (i = 2; i <= N; i++) {
            if (!comp[i]) { pr[pc++] = (uint32_t)i; phi[i] = (uint32_t)(i - 1); }
            for (j = 0; j < pc; j++) {
                uint64_t p = pr[j], m = i * p;
                if (m > N) break;
                comp[m] = 1;
                if (i % p == 0) { phi[m] = phi[i] * (uint32_t)p; break; }
                phi[m] = phi[i] * (uint32_t)(p - 1);
            }
        }
        for (k = 4; k < N; k++) {
            if (comp[k]) {
                uint64_t p = (uint64_t)phi[k] + 1;
                if (p <= L && !comp[p] && k < 2 * p) good[p] = 1;
            }
        }
        terms = (uint32_t *)malloc(((size_t)L + 2) * sizeof(uint32_t));
        if (!terms) abort();
        terms[tc++] = 2;
        for (i = 3; i <= L; i++)
            if (good[i]) terms[tc++] = (uint32_t)i;
        free(A138539_terms);
        A138539_terms = terms;
        A138539_cnt = tc;
        free(phi); free(comp); free(good); free(pr);
        L *= 2;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if ((size_t)n > A138539_cnt) A138539_build(n);
    return (seq_t)A138539_terms[n - 1];
}
