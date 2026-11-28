/*
 * A045827  a(n) = A005872(n)/6.
 * https://oeis.org/A045827
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005872(n)/6 = Sum_{j odd, j^2<n, m=(n-j^2)/2, m==1 (mod
 *            3)} Sum_{d|m} chi_{-3}(d); a(2n)=0
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int64_t A045827_divsum(uint64_t m) {
    int64_t s = 0;
    uint64_t d;
    for (d = 1; d * d <= m; d++) {
        if (m % d == 0) {
            uint64_t e = m / d;
            int cd = (d % 3 == 1) ? 1 : (d % 3 == 2 ? -1 : 0);
            int ce = (e % 3 == 1) ? 1 : (e % 3 == 2 ? -1 : 0);
            s += cd;
            if (e != d) s += ce;
        }
    }
    return s;
}

seq_t a(idx_t n) {
    if (n % 2 == 0) return (seq_t)0;
    uint64_t total = 0;
    uint64_t j;
    for (j = 1; j * j < (uint64_t)n; j += 2) {
        uint64_t m = ((uint64_t)n - j * j) / 2;
        if (m % 3 != 1) continue;
        total += (uint64_t)A045827_divsum(m);
    }
    return (seq_t)total;
}
