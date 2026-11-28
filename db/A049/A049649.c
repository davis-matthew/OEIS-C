/*
 * A049649  T(n,n+3), array T given by A049639.
 * https://oeis.org/A049649
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{(x,y): 0<=x<=floor(n/2), 0<=y<=floor((n+3)/2),
 *            gcd(x,y)=1}, i.e. T(n,n+3) of A049639, counted directly
 * Range:     u8 n <= 38, u16 n <= 500, u32 n <= 500, u64 n <= 500,
 *            u128 n <= 500, big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A049649_gcd(uint64_t x, uint64_t y) {
    while (y != 0) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    uint64_t A = (uint64_t)(n / 2);
    uint64_t B = (uint64_t)((n + 3) / 2);
    uint64_t cnt = 0;
    if (A >= 1) cnt++;
    if (B >= 1) cnt++;
    for (uint64_t x = 1; x <= A; x++) {
        for (uint64_t y = 1; y <= B; y++) {
            if (A049649_gcd(x, y) == 1) cnt++;
        }
    }
    return (seq_t)cnt;
}
