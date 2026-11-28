/*
 * A170816  a(n)=A140475(n)-A141468(n).
 * https://oeis.org/A170816
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A140475(n) - A141468(n), where A140475 = 1 then primes >
 *            3 (the (n+1)-th prime for n>1), and A141468 = 0 then the
 *            nonprimes 1,4,6,8,9,...; computed by a growing sieve of
 *            Eratosthenes
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *A170816_res = NULL;
static uint64_t A170816_K = 0;

static void A170816_build(uint64_t n)
{
    uint64_t L = 1024;
    for (;;) {
        char *c = (char *)calloc((size_t)L + 1, 1); /* 1 => composite */
        if (!c) abort();
        c[0] = 1; c[1] = 1;
        for (uint64_t p = 2; p * p <= L; ++p)
            if (!c[p])
                for (uint64_t m = p * p; m <= L; m += p) c[m] = 1;
        uint64_t pc = 0;
        for (uint64_t i = 2; i <= L; ++i) if (!c[i]) ++pc;
        uint64_t qc = 1 + (L - pc); /* 0 plus nonprimes 1..L */
        uint64_t K = (pc - 1 < qc) ? pc - 1 : qc;
        if (K >= n) {
            uint64_t *P = (uint64_t *)malloc((size_t)pc * sizeof(uint64_t));
            uint64_t *Q = (uint64_t *)malloc((size_t)qc * sizeof(uint64_t));
            uint64_t *R = (uint64_t *)malloc((size_t)(K + 1) * sizeof(uint64_t));
            if (!P || !Q || !R) abort();
            uint64_t pi = 0, qi = 0;
            Q[qi++] = 0;
            for (uint64_t i = 1; i <= L; ++i) {
                if (c[i]) Q[qi++] = i;
                else P[pi++] = i;
            }
            for (uint64_t i = 1; i <= K; ++i) {
                uint64_t x = (i == 1) ? 1 : P[i];
                R[i] = x - Q[i - 1];
            }
            free(P); free(Q); free(c);
            free(A170816_res);
            A170816_res = R;
            A170816_K = K;
            return;
        }
        free(c);
        L *= 2;
    }
}

seq_t a(idx_t n)
{
    uint64_t k = (uint64_t)n;
    if (k > A170816_K) A170816_build(k);
    return (seq_t)A170816_res[k];
}
