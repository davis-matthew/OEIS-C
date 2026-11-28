/*
 * A071994  a(n) = Sum_{k=1..n} A003159(k).
 * https://oeis.org/A071994
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} A003159(k), where A003159 lists the numbers
 *            whose binary representation ends in an even number of zeros;
 *            computed by direct enumeration
 * Range:     u8 n <= 18, u16 n <= 295, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t s = 0;
    uint64_t cnt = 0;
    uint64_t m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        uint64_t t = m;
        int z = 0;
        while ((t & 1) == 0) {
            t >>= 1;
            z++;
        }
        if ((z & 1) == 0) {
            cnt++;
            s += (seq_t)m;
        }
    }
    return s;
}
