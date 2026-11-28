/*
 * A190209  Positions of 1 in A190207; complement of A190208.
 * https://oeis.org/A190209
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A190207(k)=1, where A190207(k) =
 *            floor(k*(u+v)) - floor(k*u) - floor(k*v), u=sqrt(7), v=1/u;
 *            found by scanning k upward
 * Range:     u8 n <= 128, u16 n <= 5500, u32 n <= 5500, u64 n <= 5500,
 *            u128 n <= 5500, big any n
 * Validated: full, pass, 5500 terms through n = 5500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A190209_isqrt(uint64_t x) {
    uint64_t lo = 0, hi = 4294967296ULL;
    if (x < hi * hi) hi = 4294967295ULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid) lo = mid; else hi = mid - 1;
    }
    return lo;
}

static int A190209_flag(uint64_t k) {
    uint64_t k2 = k * k;
    uint64_t t1 = A190209_isqrt(k2 * 7);
    uint64_t t2 = A190209_isqrt(k2 / 7);
    uint64_t t3 = A190209_isqrt((k2 * 64) / 7);
    return (t3 - t1 - t2) == 1;
}

seq_t a(idx_t n) {
    uint64_t cnt = 0, k = 0;
    while (cnt < (uint64_t)n) {
        k++;
        if (A190209_flag(k)) cnt++;
    }
    return (seq_t)k;
}
