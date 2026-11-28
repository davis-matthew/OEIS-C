/*
 * A188473  Positions of 1 in A188472.
 * https://oeis.org/A188473
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188472, where A188472(m) =
 *            [6r]-[mr]-[6r-mr], r=(1+sqrt(5))/2. Computed by a linear scan
 *            over m, counting m with A188472(m)=1
 * Range:     u8 n <= 74, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static unsigned __int128 A188473_isqrt(unsigned __int128 x) {
    unsigned __int128 e = (unsigned __int128)sqrtl((long double)x);
    while (e * e > x) e--;
    while ((e + 1) * (e + 1) <= x) e++;
    return e;
}

/* floor(k*r) for signed k */
static __int128 A188473_floor_phi(int64_t k) {
    if (k == 0) return 0;
    int64_t t = k < 0 ? -k : k;
    unsigned __int128 s = A188473_isqrt((unsigned __int128)5 * (unsigned __int128)t * (unsigned __int128)t);
    __int128 f = (__int128)(((unsigned __int128)t + s) >> 1);
    return k > 0 ? f : -(f + 1);
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    int64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        __int128 v = 9 - (A188473_floor_phi(m) + A188473_floor_phi(6 - m));
        if (v == 1) count++;
    }
    return (seq_t)m;
}
