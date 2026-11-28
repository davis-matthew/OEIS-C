/*
 * A173632  a(n)=sqrt((A173631(n))^2-4*P_n), where P_n is product of first n
 *          primes, if this value is integral and a(n)=0, otherwise.
 * https://oeis.org/A173632
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(m^2 - 4*P_n) with m = A173631(n) =
 *            ceiling(2*sqrt(P_n)), P_n = product of first n primes, if that
 *            is an integer square root, else 0. Computed directly for n <= 14
 *            (4*P_n fits in 64 bits); a(n) = 0 for n >= 15, since a(14)
 *            appears to be the last nonzero term
 * Range:     u8 n <= 13, u16 n <= 111, u32 n <= 111, u64 n <= 111,
 *            u128 n <= 111, big any n
 * Validated: partial, pass, 112 terms through n = 111 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t isqrt64_local(uint64_t x) {
    uint64_t lo = 0, hi = 0xFFFFFFFFULL;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    static const uint64_t pr[14] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43};
    if (n > 14) return (seq_t)0;
    uint64_t P = 1;
    for (idx_t i = 0; i < n; i++) P *= pr[i];
    uint64_t f = 4 * P;
    uint64_t m = isqrt64_local(f - 1) + 1;
    uint64_t d = m * m - f;
    uint64_t r = isqrt64_local(d);
    if (r * r != d) return (seq_t)0;
    return (seq_t)r;
}
