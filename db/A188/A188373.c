/*
 * A188373  Positions of 1 in A188371; complement of A188372.
 * https://oeis.org/A188373
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188371, where A188371(m) =
 *            floor(m*r) - floor(6*r) - floor((m-6)*r), r = 1/sqrt(2); found
 *            by scanning m upward and counting the 1s
 * Range:     u8 n <= 61, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A188373_isqrt(uint64_t x)
{
    uint64_t s = (uint64_t)sqrt((double)x);
    while (s * s > x) s--;
    while ((s + 1) * (s + 1) <= x) s++;
    return s;
}

/* floor(k / sqrt(2)) for any integer k */
static int64_t A188373_f(int64_t k)
{
    if (k >= 0) {
        uint64_t u = (uint64_t)k;
        return (int64_t)A188373_isqrt(u * u / 2);
    } else {
        uint64_t u = (uint64_t)(-k);
        return -(int64_t)(A188373_isqrt(u * u / 2) + 1);
    }
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    int64_t m = 0;
    const int64_t fk = A188373_f(6);
    while (count < (uint64_t)n) {
        m++;
        int64_t v = A188373_f(m) - fk - A188373_f(m - 6);
        if (v == 1) count++;
    }
    return (seq_t)m;
}
