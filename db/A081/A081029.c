/*
 * A081029  Highly central numbers: numbers having a centrality higher than
 *          that of any larger number.
 * https://oeis.org/A081029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A018804(k)/k^2 > A018804(m)/m^2 for all m >
 *            k; computed by sieving A018804 and a suffix-maximum scan, with
 *            the tail m > L bounded by d(m)^3 <= 4m
 * Range:     u8 n <= 27, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static uint64_t *A081029_terms = 0;
static uint64_t A081029_cnt = 0;

static void A081029_build(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)(L + 1), sizeof(uint32_t));
    uint64_t *P = (uint64_t *)malloc((size_t)(L + 1) * sizeof(uint64_t));
    unsigned char *mem = (unsigned char *)calloc((size_t)(L + 1), 1);
    for (uint64_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    P[0] = 0;
    P[1] = 1;
    for (uint64_t m = 2; m <= L; m++) {
        uint64_t p = spf[m], r = m, pe = 1, e = 0;
        while (r % p == 0) {
            r /= p;
            e++;
            if (r % p == 0) pe *= p;
        }
        P[m] = P[r] * (pe * ((e + 1) * p - e));
    }
    /* suffix maximum of centrality */
    uint64_t best = 0;
    for (uint64_t k = L; k >= 1; k--) {
        if (best == 0) {
            /* no larger element within range; tail check decides confirmation */
            mem[k] = 1;
            best = k;
        } else {
            unsigned __int128 lhs = (unsigned __int128)P[k] * ((unsigned __int128)best * best);
            unsigned __int128 rhs = (unsigned __int128)P[best] * ((unsigned __int128)k * k);
            if (lhs > rhs) {
                mem[k] = 1;
                best = k;
            }
        }
    }
    free(A081029_terms);
    A081029_terms = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(L / 2 + 16));
    A081029_cnt = 0;
    for (uint64_t k = 1; k <= L; k++) {
        if (!mem[k]) continue;
        unsigned __int128 lhs = (unsigned __int128)P[k] * P[k] * P[k] * ((unsigned __int128)L * L);
        unsigned __int128 rhs = 4 * (unsigned __int128)k * k * k * k * k * k;
        if (lhs < rhs) break; /* cannot confirm beyond this */
        A081029_terms[A081029_cnt++] = k;
    }
    free(spf);
    free(P);
    free(mem);
}

seq_t a(idx_t n)
{
    static uint64_t L = 0;
    while (A081029_cnt < (uint64_t)n) {
        L = L ? L * 2 : 8192;
        A081029_build(L);
    }
    return (seq_t)A081029_terms[n - 1];
}
