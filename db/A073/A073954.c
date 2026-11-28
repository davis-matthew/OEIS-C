/*
 * A073954  Numbers k such that the sum of the anti-divisors of k exceeds 2*k.
 * https://oeis.org/A073954
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k >= 2 with A066417(k) > 2*k, where A066417(k) =
 *            sigma(2k-1)+sigma(2k+1)+sigma(m)*2^(j+1)-6k-2, k=2^j*m, m odd
 *            (sieve search)
 * Range:     u8 n <= 5, u16 n <= 3971, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A073954_terms = NULL;
static size_t A073954_cnt = 0;
static uint64_t A073954_K = 0;

static void A073954_build(uint64_t K)
{
    uint64_t L = 2 * K + 2;
    uint64_t *sg = (uint64_t *)calloc((size_t)(L + 1), sizeof(uint64_t));
    uint64_t d, m;
    size_t cap = 1024, c = 0;
    uint64_t *t;
    if (!sg) return;
    for (d = 1; d <= L; d++)
        for (m = d; m <= L; m += d)
            sg[m] += d;
    t = (uint64_t *)malloc(cap * sizeof(uint64_t));
    for (uint64_t k = 2; k <= K; k++) {
        uint64_t odd = k, p2 = 2;
        while ((odd & 1ULL) == 0) { odd >>= 1; p2 <<= 1; }
        uint64_t s = sg[2 * k - 1] + sg[2 * k + 1] + sg[odd] * p2;
        if (s > 8 * k + 2) {
            if (c == cap) {
                cap *= 2;
                t = (uint64_t *)realloc(t, cap * sizeof(uint64_t));
            }
            t[c++] = k;
        }
    }
    free(sg);
    free(A073954_terms);
    A073954_terms = t;
    A073954_cnt = c;
    A073954_K = K;
}

seq_t a(idx_t n)
{
    uint64_t K = A073954_K ? A073954_K : 4096;
    while (A073954_K == 0 || A073954_cnt < (size_t)n) {
        A073954_build(K);
        K *= 2;
    }
    return (seq_t)A073954_terms[(size_t)(n - 1)];
}
