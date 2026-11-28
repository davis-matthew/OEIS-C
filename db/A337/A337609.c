/*
 * A337609  Positive integers m such that A126286^k(m) = m for some positive
 *          integer k.
 * https://oeis.org/A337609
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th positive m (increasing) with A126286(A126286(m)) =
 *            m, found by a search over m; A126286(n) = n*lpf(n+1)/lpf(n),
 *            A126286(1) = 2
 * Range:     u8 n <= 46, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A337609_lpf(uint64_t n)
{
    if (n <= 1) return n;
    if ((n & 1) == 0) return 2;
    for (uint64_t d = 3; d <= n / d; d += 2)
        if (n % d == 0) return d;
    return n;
}

static uint64_t A337609_step(uint64_t n)
{
    if (n == 1) return 2;
    uint64_t s1 = A337609_lpf(n);
    uint64_t s2 = A337609_lpf(n + 1);
    return n / s1 * s2;
}

static uint64_t *A337609_terms = 0;
static size_t A337609_cnt = 0, A337609_cap = 0;
static uint64_t A337609_next = 1;

seq_t a(idx_t n)
{
    while (A337609_cnt < (size_t)n) {
        uint64_t m = A337609_next++;
        uint64_t k = A337609_step(m);
        if (A337609_step(k) == m) {
            if (A337609_cnt == A337609_cap) {
                A337609_cap = A337609_cap ? A337609_cap * 2 : 1024;
                A337609_terms = (uint64_t *)realloc(A337609_terms, A337609_cap * sizeof(uint64_t));
            }
            A337609_terms[A337609_cnt++] = m;
        }
    }
    return (seq_t)A337609_terms[n - 1];
}
