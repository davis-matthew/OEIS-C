/*
 * A179873  Corresponding values of antiharmonic means B(h) to numbers h from
 *          A179871 (numbers h such that antiharmonic mean of the numbers k <
 *          h such that gcd(k, h) = 1 is an integer).
 * https://oeis.org/A179873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (2h + (-1)^omega(h))/3 where h = n-th term of A179871,
 *            i.e. n-th squarefree h (h=1 included) with 3 | 2h +
 *            (-1)^omega(h); found by sieve
 * Range:     u8 n <= 87, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t *A179873_list = 0;
static uint64_t A179873_cnt = 0;

static void A179873_build(uint64_t L)
{
    unsigned char *om = (unsigned char *)calloc(L + 1, 1);
    unsigned char *nsf = (unsigned char *)calloc(L + 1, 1);
    for (uint64_t p = 2; p <= L; ++p) {
        if (om[p] != 0) continue; /* not prime */
        for (uint64_t m = p; m <= L; m += p) om[m]++;
        if (p <= L / p) {
            uint64_t q = p * p;
            for (uint64_t m = q; m <= L; m += q) nsf[m] = 1;
        }
    }
    free(A179873_list);
    A179873_list = (uint64_t *)malloc((L + 1) * sizeof(uint64_t));
    A179873_cnt = 0;
    for (uint64_t h = 1; h <= L; ++h) {
        if (nsf[h]) continue;
        uint64_t t = 2 * h;
        t = (om[h] & 1) ? t - 1 : t + 1;
        if (t % 3 == 0) A179873_list[A179873_cnt++] = t / 3;
    }
    free(om);
    free(nsf);
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    if (n == 0) return 0;
    while (L == 0 || A179873_cnt < (uint64_t)n) {
        L = L ? L * 2 : 4096;
        A179873_build(L);
    }
    return (seq_t)A179873_list[n - 1];
}
