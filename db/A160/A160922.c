/*
 * A160922  Numbers k such that A000217(k)/A006218(k) is an integer.
 * https://oeis.org/A160922
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  more, nonn
 * Formula:   a(n) = n-th k with A006218(k) | k*(k+1)/2; found by a linear
 *            sieve of d(k) with running sum, doubling the limit as needed
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A160922_terms[256];
static size_t A160922_cnt = 0;
static uint64_t A160922_limit = 0;

static void A160922_scan(uint64_t L)
{
    uint32_t *d = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint8_t *e = (uint8_t *)calloc((size_t)L + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)(L / 8) + 100));
    size_t np = 0;
    uint64_t D = 0;
    size_t found = 0;
    uint64_t i;
    if (!d || !e || !pr) { free(d); free(e); free(pr); return; }
    d[1] = 1;
    for (i = 1; i <= L; i++) {
        size_t j;
        if (i >= 2) {
            if (d[i] == 0) {
                d[i] = 2; e[i] = 1;
                pr[np++] = (uint32_t)i;
            }
            for (j = 0; j < np; j++) {
                uint64_t p = pr[j];
                uint64_t m = i * p;
                if (m > L) break;
                if (i % p == 0) {
                    e[m] = (uint8_t)(e[i] + 1);
                    d[m] = d[i] / (uint32_t)(e[i] + 1) * (uint32_t)(e[i] + 2);
                    break;
                } else {
                    e[m] = 1;
                    d[m] = d[i] * 2;
                }
            }
        }
        D += d[i];
        {
            uint64_t T = (i % 2 == 0) ? (i / 2) * (i + 1) : i * ((i + 1) / 2);
            if (T % D == 0 && found < 256) {
                A160922_terms[found++] = i;
            }
        }
    }
    A160922_cnt = found;
    free(d); free(e); free(pr);
}

seq_t a(idx_t n)
{
    while (A160922_cnt < (size_t)n) {
        if (A160922_limit >= ((uint64_t)1 << 32)) return 0;
        A160922_limit = A160922_limit ? A160922_limit * 2 : ((uint64_t)1 << 20);
        A160922_scan(A160922_limit);
    }
    return (seq_t)A160922_terms[n - 1];
}
