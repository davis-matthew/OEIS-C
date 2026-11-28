/*
 * A134744  First differences of A084663.
 * https://oeis.org/A134744
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A084663(n+1) - A084663(n) = gcd(A084663(n), n+1), where
 *            A084663(1) = 8, A084663(n) = A084663(n-1) + gcd(A084663(n-1), n)
 * Range:     u8 n <= 123, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static idx_t A134744_m = 0;
static seq_t A134744_b = 0;

seq_t a(idx_t n)
{
    if (A134744_m == 0 || A134744_m > n) {
        A134744_m = 1;
        A134744_b = (seq_t)8;
    }
    /* A134744_b = A084663(A134744_m) */
    while (A134744_m < n) {
        A134744_b += gcd(A134744_b, (seq_t)(A134744_m + 1));
        A134744_m++;
    }
    return gcd(A134744_b, (seq_t)(n + 1));
}
