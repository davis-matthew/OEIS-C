/*
 * A045830  a(n) = A005927(n)/2.
 * https://oeis.org/A045830
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005927(n)/2; A005927(n)=0 unless n==3 or 4 (mod 8).
 *            n=8k+3: a(n) = r3(n)/4 (r3 = number of representations as sum of
 *            3 squares); n=4m (m odd): a(n) = r3(m)/2. r3 is computed by
 *            direct counting
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A045830_isqrt(uint64_t v) {
    uint64_t r = (uint64_t)sqrt((double)v);
    while (r * r > v) r--;
    while ((r + 1) * (r + 1) <= v) r++;
    return r;
}

static uint64_t A045830_r3(uint64_t N) {
    uint64_t s = A045830_isqrt(N);
    uint64_t cnt = 0;
    for (uint64_t x = 0; x <= s; x++) {
        uint64_t x2 = x * x;
        if (x2 > N) break;
        for (uint64_t y = 0; y <= s; y++) {
            uint64_t y2 = y * y;
            if (x2 + y2 > N) break;
            uint64_t rem = N - x2 - y2;
            uint64_t z = A045830_isqrt(rem);
            if (z * z == rem) {
                cnt += (x ? 2 : 1) * (y ? 2 : 1) * (z ? 2 : 1);
            }
        }
    }
    return cnt;
}

seq_t a(idx_t n) {
    if (n % 8 == 3) {
        return (seq_t)(A045830_r3((uint64_t)n) / 4);
    }
    if (n % 8 == 4) {
        return (seq_t)(A045830_r3((uint64_t)(n / 4)) / 2);
    }
    return 0;
}
