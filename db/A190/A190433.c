/*
 * A190433  Positions of 1 in A190431.
 * https://oeis.org/A190433
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190431, where A190431(m) =
 *            floor((3m+1)*phi) - 3*floor(m*phi) - 1; found by a linear scan
 * Range:     u8 n <= 83, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static unsigned long long A190433_fsqrt5(unsigned long long m) {
    unsigned __int128 t = (unsigned __int128)5 * m * m;
    unsigned long long s = (unsigned long long)sqrtl((long double)t);
    while ((unsigned __int128)s * s > t) s--;
    while ((unsigned __int128)(s + 1) * (s + 1) <= t) s++;
    return s;
}

static unsigned long long A190433_fphi(unsigned long long m) {
    return (m + A190433_fsqrt5(m)) / 2ULL;
}

static unsigned long long A190433_val(unsigned long long m) {
    return A190433_fphi(3ULL * m + 1ULL) - 3ULL * A190433_fphi(m) - 1ULL;
}

seq_t a(idx_t n) {
    unsigned long long cnt = 0, m = 0;
    unsigned long long target = (unsigned long long)n;
    while (cnt < target) {
        m++;
        if (A190433_val(m) == 1ULL) cnt++;
    }
    return (seq_t)m;
}
