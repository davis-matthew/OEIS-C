/*
 * A188372  Positions of 0 in A188371; complement of A188373.
 * https://oeis.org/A188372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A188371(k) = 0, where A188371(k) =
 *            floor(k/r) - floor(6/r) - floor((k-6)/r), r = sqrt(2); found by
 *            linear scan
 * Range:     u8 n <= 194, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188372_isqrt(uint64_t x)
{
    uint64_t lo = 0, hi = 4294967296ULL; /* answer in [lo, hi) */
    while (hi - lo > 1) {
        uint64_t mid = (lo + hi) >> 1;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

/* floor(m / sqrt(2)) for m >= 0 */
static uint64_t A188372_fd(uint64_t m)
{
    return A188372_isqrt(m * m / 2);
}

/* A188371(k) for k >= 1, as signed value */
static int64_t A188372_v(uint64_t k)
{
    int64_t fk = (int64_t)A188372_fd(6);
    int64_t fn = (int64_t)A188372_fd(k);
    int64_t fnk;
    if (k >= 6) fnk = (int64_t)A188372_fd(k - 6);
    else fnk = -((int64_t)A188372_fd(6 - k) + 1);
    return fn - fk - fnk;
}

seq_t a(idx_t n)
{
    uint64_t count = 0, k = 0;
    while (count < (uint64_t)n) {
        k++;
        if (A188372_v(k) == 0) count++;
    }
    return (seq_t)k;
}
