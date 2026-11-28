/*
 * A003622  The Wythoff compound sequence AA: a(n) = floor(n*phi^2) - 1, where
 *          phi = (1+sqrt(5))/2.
 * https://oeis.org/A003622
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, nice
 * Formula:   a(n) = floor(n*phi) + n - 1 = 2n - 1 + floor(n*(phi-1)), the floor
 *            taken exactly from a convergent of phi-1 with denominator near
 *            2^64
 * Range:     u8 n <= 98, u16 n <= 20000, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-22)
 * Helpers:   beatty_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/beatty_u64.h"

seq_t a(idx_t n)
{
    /* phi - 1 ~ 7540113804746346429 / 12200160415121876738 (phi - 1 is larger) */
    uint64_t f = beatty_u64((uint64_t)n, 7540113804746346429ULL, 12200160415121876738ULL, 1);
    return (seq_t)n + (seq_t)n - (seq_t)1 + (seq_t)f;
}
