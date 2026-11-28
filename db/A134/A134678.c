/*
 * A134678  Where records occur in A069360.
 * https://oeis.org/A134678
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index m of the n-th strict record of A069360, where
 *            A069360(m) = #{primes p<=q : p+q = 4m}; found by incremental
 *            sieve and search
 * Range:     u8 n <= 18, u16 n <= 96, u32 n <= 106, u64 n <= 106,
 *            u128 n <= 106, big any n
 * Validated: full, pass, 106 terms through n = 106 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A134678_MAXREC 4096

static uint64_t A134678_rec[A134678_MAXREC];
static size_t A134678_nrec = 0;
static uint64_t A134678_m = 0;
static uint64_t A134678_best = 0;
static uint64_t A134678_L = 0;
static unsigned char *A134678_comp = 0;
static uint32_t *A134678_pr = 0;
static size_t A134678_np = 0;

static void A134678_build(uint64_t L)
{
    if (A134678_comp) free(A134678_comp);
    if (A134678_pr) free(A134678_pr);
    A134678_comp = (unsigned char *)calloc((size_t)L + 1, 1);
    A134678_comp[0] = 1;
    A134678_comp[1] = 1;
    for (uint64_t i = 2; i * i <= L; i++)
        if (!A134678_comp[i])
            for (uint64_t j = i * i; j <= L; j += i)
                A134678_comp[j] = 1;
    size_t c = 0;
    for (uint64_t i = 2; i <= L; i++)
        if (!A134678_comp[i]) c++;
    A134678_pr = (uint32_t *)malloc(sizeof(uint32_t) * (c + 1));
    size_t k = 0;
    for (uint64_t i = 2; i <= L; i++)
        if (!A134678_comp[i]) A134678_pr[k++] = (uint32_t)i;
    A134678_np = k;
    A134678_L = L;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A134678_L == 0) {
        A134678_build(1u << 16);
        A134678_m = 0;
        A134678_best = 0;
        A134678_nrec = 0;
    }
    while (A134678_nrec < (size_t)n && A134678_nrec < A134678_MAXREC) {
        uint64_t m = ++A134678_m;
        uint64_t s = 4 * m;
        if (s > A134678_L) {
            uint64_t L = A134678_L;
            while (s > L) L *= 2;
            A134678_build(L);
        }
        uint64_t two_m = 2 * m;
        uint64_t cnt = 0;
        for (size_t i = 0; i < A134678_np; i++) {
            uint64_t p = A134678_pr[i];
            if (p > two_m) break;
            if (!A134678_comp[s - p]) cnt++;
        }
        if (cnt > A134678_best) {
            A134678_best = cnt;
            A134678_rec[A134678_nrec++] = m;
        }
    }
    return (seq_t)A134678_rec[n - 1];
}
