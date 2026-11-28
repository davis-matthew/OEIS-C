/*
 * A185846  Primes in A002049.
 * https://oeis.org/A185846
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime among A002049(k) = Sum_{i=1..k} A002048(i);
 *            computed by sieving A002048, then taking its partial sums and
 *            testing each for primality
 * Range:     u8 n <= 4, u16 n <= 22, u32 n <= 2270, u64 n <= 8849,
 *            u128 n <= 8849, big any n
 * Validated: full, pass, 8849 terms through n = 8849 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *pA185846_P = 0;
static idx_t pA185846_cnt = 0;

static void pA185846_build(idx_t N) {
    uint64_t L = (uint64_t)N * 16 + 64;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)(L + 1), 1);
        uint64_t *t = (uint64_t *)malloc((size_t)N * sizeof(uint64_t));
        idx_t k = 0;
        uint64_t c = 1;
        int ok = 1;
        while (k < N) {
            if (c > L) { ok = 0; break; }
            if (!mark[c]) {
                long long j;
                uint64_t s = c;
                t[k++] = c;
                for (j = (long long)k - 2; j >= 0; j--) {
                    s += t[j];
                    if (s > L) break;
                    mark[s] = 1;
                }
            }
            c++;
        }
        free(mark);
        if (ok) {
            idx_t i;
            uint64_t sum = 0;
            idx_t pc = 0;
            uint64_t *pr = (uint64_t *)malloc((size_t)N * sizeof(uint64_t));
            for (i = 0; i < N; i++) {
                sum += t[i];
                if (is_prime_u64(sum)) pr[pc++] = sum;
            }
            free(t);
            free(pA185846_P);
            pA185846_P = pr;
            pA185846_cnt = pc;
            return;
        }
        free(t);
        L *= 2;
    }
}

seq_t a(idx_t n) {
    static idx_t N = 0;
    while (n > pA185846_cnt) {
        if (N == 0) N = 1024;
        else N *= 2;
        pA185846_build(N);
    }
    return (seq_t)pA185846_P[n - 1];
}
