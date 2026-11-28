/*
 * A325573  Odd numbers k that have divisor d > 1 such that
 *          A048720(A065621(d),k/d) = k.
 * https://oeis.org/A325573
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th odd k having a divisor d>1 with
 *            A048720(A065621(d),k/d) = k; found by a sieve over odd d>1 and
 *            odd m (k=d*m), doubling the limit as needed
 * Range:     u8 n <= 21, u16 n <= 1256, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A325573_rev(uint64_t n)
{
    uint64_t low = n & (~n + 1);
    return n ^ ((n - low) << 1);
}

static uint64_t A325573_clmul(uint64_t i, uint64_t j)
{
    uint64_t r = 0;
    while (j) {
        if (j & 1) r ^= i;
        i <<= 1;
        j >>= 1;
    }
    return r;
}

static uint64_t *A325573_terms = 0;
static uint64_t A325573_count = 0;
static uint64_t A325573_limit = 0;

static void A325573_build(uint64_t limit)
{
    unsigned char *mark = (unsigned char *)calloc((size_t)(limit + 1), 1);
    uint64_t d, m, k, c = 0;
    if (!mark) return;
    for (d = 3; d <= limit; d += 2) {
        uint64_t r = A325573_rev(d);
        for (m = 1; d * m <= limit; m += 2) {
            k = d * m;
            if (!mark[k] && A325573_clmul(r, m) == k) mark[k] = 1;
        }
    }
    for (k = 1; k <= limit; k += 2) if (mark[k]) c++;
    free(A325573_terms);
    A325573_terms = (uint64_t *)malloc((size_t)(c + 1) * sizeof(uint64_t));
    c = 0;
    for (k = 1; k <= limit; k += 2) if (mark[k]) A325573_terms[c++] = k;
    A325573_count = c;
    A325573_limit = limit;
    free(mark);
}

seq_t a(idx_t n)
{
    if (A325573_limit == 0) A325573_build(1024);
    while (A325573_count < (uint64_t)n) A325573_build(A325573_limit * 2);
    return (seq_t)A325573_terms[n - 1];
}
