/*
 * A004943  a(n) = round(n*phi^8), where phi is the golden ratio, A001622.
 * https://oeis.org/A004943
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = round(n*phi^8) = floor(2n*phi^8) - floor(n*phi^8)
 *            (floor(x + 1/2) = floor(2x) - floor(x)), with phi^8 = 46 + b and
 *            2*phi^8 = 93 + c; floor(n*b) and floor(n*c) taken exactly from
 *            convergents with denominators near 2^64
 * Range:     u8 n <= 5, u16 n <= 1395, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    /* frac(phi^8) ~ 2408601003642486721 / 2460986135945634432 (frac is smaller) */
    uint64_t fb = beatty_u64(m, 2408601003642486721ULL, 2460986135945634432ULL, 0);
    /* frac(2 phi^8) ~ 1178107935669669505 / 1230493067972817216 (frac is smaller) */
    uint64_t fc = beatty_u64(m, 1178107935669669505ULL, 1230493067972817216ULL, 0);
    /* floor(2n phi^8) - floor(n phi^8) = 93n + fc - 46n - fb = 47n + fc - fb */
    return (seq_t)47 * (seq_t)n + (seq_t)fc - (seq_t)fb;
}
