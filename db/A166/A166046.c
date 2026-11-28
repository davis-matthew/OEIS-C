/*
 * A166046  The 4k+3 integers corresponding to the record positions in
 *          A165601.
 * https://oeis.org/A166046
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search over m = 4k+3 for records of A165601(k) =
 *            Sum_{i=0..(m-1)/2} J(i,m). Write m = f*g^2 with f squarefree.
 *            Let psi = (./f) and r = product of the primes dividing g but not
 *            f. Then A165601 = T0(f) * Prod_{p|r} (1 - psi(p)), where T0(f) =
 *            (2 - (2/f)) * h(-f) for f > 3, and T0(3) = 1. The class...
 * Range:     u8 n <= 6, u16 n <= 60, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: full, pass, 121 terms through n = 120 (2026-11-26)
 * Helpers:   jacobi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/jacobi.h"

static uint64_t *A166046_recs = NULL;
static size_t A166046_nrec = 0;
static size_t A166046_caprec = 0;
static uint64_t A166046_M = 0;

static void A166046_push(uint64_t m)
{
    if (A166046_nrec >= A166046_caprec) {
        size_t nc = A166046_caprec ? A166046_caprec * 2 : 256;
        A166046_recs = (uint64_t *)realloc(A166046_recs, nc * sizeof(uint64_t));
        A166046_caprec = nc;
    }
    A166046_recs[A166046_nrec++] = m;
}

static void A166046_build(uint64_t M)
{
    size_t H = (size_t)(M / 4 + 1);
    uint32_t *cnt = (uint32_t *)calloc(H, sizeof(uint32_t));
    uint32_t *spf = (uint32_t *)calloc((size_t)(M + 1), sizeof(uint32_t));
    uint64_t a, b, c, i, j, m;

    /* count reduced forms (a,b,c), b odd, |b|<=a<=c, D = 4ac - b^2 */
    for (a = 1; 3 * a * a <= M; a++) {
        for (b = 1; b <= a; b += 2) {
            uint64_t D = 4 * a * a - b * b;
            for (c = a; D <= M; c++, D += 4 * a) {
                size_t idx = (size_t)((D - 3) / 4);
                cnt[idx]++;
                if (b != a && c != a) cnt[idx]++; /* the form with -b */
            }
        }
    }

    /* smallest prime factor sieve */
    for (i = 2; i <= M; i++) {
        if (spf[i] == 0) {
            spf[i] = (uint32_t)i;
            if (i <= M / i)
                for (j = i * i; j <= M; j += i)
                    if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }

    A166046_nrec = 0;
    int64_t best = INT64_MIN;
    for (m = 3; m <= M; m += 4) {
        uint64_t x = m, f = 1;
        uint64_t rp[24];
        int k = 0;
        while (x > 1) {
            uint64_t p = spf[x];
            int e = 0;
            while (x % p == 0) { x /= p; e++; }
            if (e & 1) f *= p;
            else rp[k++] = p;
        }
        int64_t T;
        if (f == 3) {
            T = 1;
        } else {
            int j2 = ((f & 7) == 7 || (f & 7) == 1) ? 1 : -1;
            T = (int64_t)(2 - j2) * (int64_t)cnt[(f - 3) / 4];
        }
        for (int t = 0; t < k && T != 0; t++) {
            int js = jacobi(rp[t] % f, f);
            T *= (int64_t)(1 - js);
        }
        if (T > best) {
            best = T;
            A166046_push(m);
        }
    }

    free(cnt);
    free(spf);
}

seq_t a(idx_t n)
{
    while ((uint64_t)A166046_nrec <= (uint64_t)n) {
        A166046_M = A166046_M ? A166046_M * 2 : ((uint64_t)1 << 16);
        A166046_build(A166046_M);
    }
    return (seq_t)A166046_recs[n];
}
