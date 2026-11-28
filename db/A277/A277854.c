/*
 * A277854  Frequent terms, i.e., values such that no smaller value appears
 *          more often, in A075771 = quotient + remainder of Euclidean
 *          division of n^2 by prime(n).
 * https://oeis.org/A277854
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th value v (increasing) such that no smaller value
 *            occurs more often than v in A075771, where A075771(m) =
 *            floor(m^2/prime(m)) + (m^2 mod prime(m)); computed by counting
 *            frequencies over all m (a sieve plus a count search)
 * Range:     u8 n <= 13, u16 n <= 16, u32 n <= 17, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static uint64_t *A277854_terms = NULL;
static size_t A277854_nt = 0;

static void A277854_compute(uint64_t V)
{
    uint32_t *cnt = (uint32_t *)calloc((size_t)V + 2, sizeof(uint32_t));
    uint64_t L = (uint64_t)1 << 22;
    bool done = false;
    if (!cnt) abort();
    while (!done) {
        uint64_t half = L / 2 + 1;           /* index i represents 2i+1 */
        unsigned char *comp = (unsigned char *)calloc((size_t)half, 1);
        uint64_t i, j, m = 0, m0 = 0;
        if (!comp) abort();
        for (i = 1; (2 * i + 1) * (2 * i + 1) <= L; i++) {
            if (comp[i]) continue;
            uint64_t p = 2 * i + 1;
            for (j = (p * p - 1) / 2; j < half; j += p) comp[j] = 1;
        }
        for (j = 0; j < (size_t)V + 2; j++) cnt[j] = 0;
        for (i = 0; i < half && !done; i++) {
            uint64_t p;
            if (i == 0) p = 2;
            else {
                if (comp[i]) continue;
                p = 2 * i + 1;
                if (p > L) break;
            }
            m++;
            uint64_t sq = m * m;
            uint64_t q = sq / p, r = sq % p;
            uint64_t val = q + r;
            if (val <= V) cnt[val]++;
            if (!m0 && m > 10 && q > V + 1) m0 = m;
            if (m0 && m >= m0 + m0 / 16 + 10) done = true;
        }
        free(comp);
        if (!done) L *= 2;
    }
    {
        size_t cap = 64, nt = 0;
        uint64_t *t = (uint64_t *)malloc(cap * sizeof(uint64_t));
        uint32_t best = 0;
        uint64_t v;
        if (!t) abort();
        for (v = 1; v <= V; v++) {
            if (cnt[v] > 0 && cnt[v] >= best) {
                best = cnt[v];
                if (nt == cap) {
                    cap *= 2;
                    t = (uint64_t *)realloc(t, cap * sizeof(uint64_t));
                    if (!t) abort();
                }
                t[nt++] = v;
            }
        }
        free(A277854_terms);
        A277854_terms = t;
        A277854_nt = nt;
    }
    free(cnt);
}

seq_t a(idx_t n)
{
    static uint64_t V = 0;
    if (V == 0) V = 4096;
    while (A277854_nt < (size_t)n || A277854_terms == NULL) {
        A277854_compute(V);
        if (A277854_nt >= (size_t)n) break;
        V *= 2;
    }
    return (seq_t)A277854_terms[(size_t)n - 1];
}
