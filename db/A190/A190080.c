/*
 * A190080  a(n) = n + [n*r/s] + [n*t/s]; r=1, s=cos(Pi/5), t=sec(Pi/5).
 * https://oeis.org/A190080
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + [n*sec(Pi/5)] + [n*(sec(Pi/5))^2]; sec(Pi/5) =
 *            sqrt(5)-1 and sec(Pi/5)^2 = 6-2 sqrt(5), so a(n) = 4n + [n
 *            frac(sqrt5)] - [n frac(2 sqrt5)] - 1, each floor taken exactly from
 *            a convergent with denominator near 2^64
 * Range:     u8 n <= 68, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    /* sqrt(5) - 2 ~ 1440033597185408060 / 6100080207560938369 (it is larger) */
    uint64_t f1 = beatty_u64(m, 1440033597185408060ULL, 6100080207560938369ULL, 1);
    /* 2 sqrt(5) - 4 ~ 6100080207560938369 / 12920177213714580768 (it is smaller) */
    uint64_t f2 = beatty_u64(m, 6100080207560938369ULL, 12920177213714580768ULL, 0);
    /* [n(sqrt5-1)] = n + f1;  [n(6-2 sqrt5)] = 6n - [2n sqrt5] - 1 = 2n - f2 - 1 (n >= 1) */
    if (m == 0) return (seq_t)0;
    return (seq_t)4 * (seq_t)n + (seq_t)f1 - (seq_t)f2 - (seq_t)1;
}
