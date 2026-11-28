/*
 * A128655  Primes occurring in A084704 exactly 4 times.
 * https://oeis.org/A128655
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p that occurs exactly 4 times in A084704,
 *            where A084704(m) = smallest prime p > prime(m) with
 *            (p+prime(m))/2 prime; computed by sieve + counting, doubling the
 *            limit as needed
 * Range:     u8 none, u16 n <= 34, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint32_t *A128655_terms = NULL;
static size_t A128655_cnt = 0;
static uint32_t A128655_limit = 0;

static void A128655_build(uint32_t L)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    unsigned char *cnt = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t *pr;
    size_t np = 0, i, j, k;
    uint32_t m;
    if (!comp || !cnt) abort();
    comp[0] = 1;
    if (L >= 1) comp[1] = 1;
    for (m = 2; (uint64_t)m * m <= L; m++) {
        if (!comp[m]) {
            uint64_t t;
            for (t = (uint64_t)m * m; t <= L; t += m) comp[t] = 1;
        }
    }
    for (m = 2; m <= L; m++) if (!comp[m]) np++;
    pr = (uint32_t *)malloc((np + 1) * sizeof(uint32_t));
    if (!pr) abort();
    j = 0;
    for (m = 2; m <= L; m++) if (!comp[m]) pr[j++] = m;

    for (i = 0; i < np; i++) {
        uint64_t q = pr[i];
        for (k = i + 1; k < np; k++) {
            uint64_t p = 2 * (uint64_t)pr[k] - q;
            if (p > L) break;
            if (!comp[p]) {
                if (cnt[p] < 5) cnt[p]++;
                break;
            }
        }
    }

    free(A128655_terms);
    A128655_terms = (uint32_t *)malloc((np + 1) * sizeof(uint32_t));
    if (!A128655_terms) abort();
    A128655_cnt = 0;
    for (m = 2; m <= L; m++)
        if (!comp[m] && cnt[m] == 4) A128655_terms[A128655_cnt++] = m;
    A128655_limit = L;
    free(pr);
    free(comp);
    free(cnt);
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A128655_limit == 0) A128655_build(1u << 16);
    while ((idx_t)A128655_cnt < n) {
        if (A128655_limit >= 0x40000000u) abort();
        A128655_build(A128655_limit * 2u);
    }
    return (seq_t)A128655_terms[(size_t)(n - 1)];
}
