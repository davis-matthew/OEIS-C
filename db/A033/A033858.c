/*
 * A033858  Numbers k such that j(k) + ud(k) = d(k), where j(k) = A033831,
 *          ud(k) = number of unitary divisors of k (A034444), d(k) = number
 *          of divisors of k (A000005).
 * https://oeis.org/A033858
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k with A033831(k) + A034444(k) = A000005(k); found
 *            by a sieved scan (smallest-prime-factor sieve, divisors
 *            enumerated from the factorization)
 * Range:     u8 n <= 28, u16 n <= 4896, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A033858_terms = 0;
static size_t A033858_cnt = 0, A033858_cap = 0;
static uint64_t A033858_next = 1;

static void A033858_scan(size_t need)
{
    uint64_t limit = 1u << 20;
    uint32_t *spf = 0;
    uint64_t built = 0;
    while (A033858_cnt < need) {
        if (A033858_next > built) {
            uint64_t i, j;
            while (limit < A033858_next) limit *= 2;
            if (built) limit *= 2;
            if (limit > 4000000000ULL) limit = 4000000000ULL;
            free(spf);
            spf = (uint32_t *)calloc((size_t)limit + 1, sizeof(uint32_t));
            if (!spf) return;
            for (i = 2; i <= limit; i++) {
                if (spf[i] == 0) {
                    for (j = i; j <= limit; j += i)
                        if (spf[j] == 0) spf[j] = (uint32_t)i;
                }
            }
            built = limit;
        }
        {
            uint64_t k = A033858_next++;
            uint64_t m = k;
            uint64_t divs[4096];
            size_t nd = 1, i;
            unsigned omg = 0;
            divs[0] = 1;
            while (m > 1) {
                uint64_t p = spf[m];
                unsigned e = 0;
                size_t cur = nd, t;
                uint64_t pw = 1;
                while (m % p == 0) { m /= p; e++; }
                omg++;
                for (t = 1; t <= e; t++) {
                    size_t q;
                    pw *= p;
                    for (q = 0; q < cur; q++)
                        divs[nd++] = divs[q] * pw;
                }
            }
            {
                uint64_t ud = (uint64_t)1 << omg;
                uint64_t fails = 0;
                if ((uint64_t)nd > 2 * ud) continue;
                for (i = 0; i < nd; i++) {
                    uint64_t d = divs[i];
                    if (d <= 2 || d * (d - 1) <= k) fails++;
                }
                if (fails == ud) {
                    if (A033858_cnt == A033858_cap) {
                        A033858_cap = A033858_cap ? A033858_cap * 2 : 1024;
                        A033858_terms = (uint64_t *)realloc(A033858_terms, A033858_cap * sizeof(uint64_t));
                    }
                    A033858_terms[A033858_cnt++] = k;
                }
            }
        }
    }
    free(spf);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A033858_cnt < (size_t)n) A033858_scan((size_t)n);
    return (seq_t)A033858_terms[n - 1];
}
