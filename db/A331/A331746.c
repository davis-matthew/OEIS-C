/*
 * A331746  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A009194(i) = A009194(j) and A331166(i) = A331166(j) for all i,
 *          j.
 * https://oeis.org/A331746
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A009194(n), A331166(n)]; computed by first-occurrence indexing
 *            of the pairs, with a cache
 * Range:     u8 n <= 212, u16 n <= 20999, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A009194_sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

static seq_t A009194_a(idx_t n)
{
    if (n == 0) return 0;
    seq_t s = A009194_sigma_of(n);
    return gcd((seq_t)n, s);
}

static seq_t A331166_rev(idx_t n)
{
    if (n == 0) return 0;
    unsigned tz = 0;
    idx_t m = n;
    while ((m & 1) == 0) {
        m >>= 1;
        ++tz;
    }
    seq_t rev = 0;
    while (m) {
        rev = (rev << 1) | (seq_t)(m & 1);
        m >>= 1;
    }
    return rev << tz;
}

static seq_t A331166_a(idx_t n)
{
    seq_t r = A331166_rev(n);
    seq_t s = (seq_t)n;
    return (s < r) ? s : r;
}

static idx_t g_cap = 0;
static uint64_t *g_rank = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > g_cap) {
        idx_t cap = (g_cap * 2 > n) ? g_cap * 2 : n;
        if (cap < 256) cap = 256;
        seq_t *X = mem_new(seq_t, (size_t)cap + 1);
        seq_t *Y = mem_new(seq_t, (size_t)cap + 1);
        idx_t *reps = (idx_t *)malloc(((size_t)cap + 1) * sizeof(idx_t));
        uint64_t *rank = (uint64_t *)malloc(((size_t)cap + 1) * sizeof(uint64_t));
        size_t nreps = 0;
        for (idx_t m = 1; m <= cap; ++m) {
            X[m] = A009194_a(m);
            Y[m] = A331166_a(m);
            size_t found = nreps;
            for (size_t k = 0; k < nreps; ++k) {
                idx_t r = reps[k];
                if (X[r] == X[m] && Y[r] == Y[m]) { found = k; break; }
            }
            if (found == nreps) {
                reps[nreps++] = m;
            }
            rank[m] = (uint64_t)found + 1;
        }
        mem_free(X);
        mem_free(Y);
        free(reps);
        if (g_rank) free(g_rank);
        g_rank = rank;
        g_cap = cap;
    }
    return (seq_t)g_rank[n];
}
