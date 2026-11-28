/*
 * A190432  Positions of 0 in A190431.
 * https://oeis.org/A190432
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m-th... i.e. a(n) = n-th index m>=1 with A190431(m)=0,
 *            where A190431(m) = floor((3m+1)*phi) - 3*floor(m*phi) - 1; found
 *            by linear scan with exact integer arithmetic
 * Range:     u8 n <= 33, u16 n <= 8345, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190432_isqrt(unsigned __int128 x) {
    uint64_t s = (uint64_t)sqrtl((long double)x);
    while ((unsigned __int128)s * s > x) s--;
    while ((unsigned __int128)(s + 1) * (s + 1) <= x) s++;
    return s;
}

/* floor(m*phi) exactly */
static uint64_t A190432_fphi(uint64_t m) {
    unsigned __int128 x = (unsigned __int128)5 * m * m;
    return (m + A190432_isqrt(x)) / 2;
}

seq_t a(idx_t n) {
    static uint64_t last_n = 0, last_m = 0;
    if (n == 0) return 0;
    if (n < last_n) { last_n = 0; last_m = 0; }
    uint64_t cnt = last_n, m = last_m;
    while (cnt < n) {
        m++;
        uint64_t fk = A190432_fphi(3 * m + 1);
        uint64_t fn = A190432_fphi(m);
        if (fk == 3 * fn + 1) cnt++;
    }
    last_n = cnt;
    last_m = m;
    return (seq_t)m;
}
