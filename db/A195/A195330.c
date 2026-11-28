/*
 * A195330  Numbers n such that A080670(n) < n.
 * https://oeis.org/A195330
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number m such that A080670(m) < m (found by a
 *            cumulative search over m, testing each m by factoring)
 * Range:     u8 n <= 8, u16 n <= 1270, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static unsigned __int128 A195330_cat(unsigned __int128 res, uint64_t num)
{
    uint64_t t = num;
    unsigned __int128 p = 1;
    do { p *= 10; t /= 10; } while (t);
    return res * p + num;
}

/* true if A080670(m) < m */
static bool A195330_test(uint64_t m)
{
    if (m == 1) return false;
    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64(m, pr, ex, &cnt);
    unsigned __int128 res = 0;
    for (size_t i = 0; i < cnt; ++i) {
        res = A195330_cat(res, pr[i]);
        if (res >= m) return false;
        if (ex[i] > 1) {
            res = A195330_cat(res, ex[i]);
            if (res >= m) return false;
        }
    }
    return res < m;
}

static uint64_t *A195330_terms = 0;
static size_t A195330_count = 0, A195330_cap = 0;
static uint64_t A195330_next = 1;

seq_t a(idx_t n)
{
    while (A195330_count < (size_t)n) {
        if (A195330_test(A195330_next)) {
            if (A195330_count == A195330_cap) {
                A195330_cap = A195330_cap ? A195330_cap * 2 : 1024;
                A195330_terms = (uint64_t *)realloc(A195330_terms, A195330_cap * sizeof(uint64_t));
            }
            A195330_terms[A195330_count++] = A195330_next;
        }
        ++A195330_next;
    }
    return (seq_t)A195330_terms[n - 1];
}
