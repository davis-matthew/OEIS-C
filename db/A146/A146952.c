/*
 * A146952  a(n) = A146950(n)/40.
 * https://oeis.org/A146952
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A061047(5*n + 3 - (n mod 2))/40, with A061047(m) =
 *            (m^2-49)/gcd(m^2-49, 49*m^2)
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A061047_a(idx_t m)
{
    seq_t nn = (seq_t)m;
    seq_t num = nn * nn - (seq_t)49;
    seq_t denom = nn * nn;
    denom *= (seq_t)49;
    seq_t g = gcd(num, denom);
    return num / g;
}

seq_t a(idx_t n)
{
    idx_t m = 5 * n + 3 - (n % 2);
    return A061047_a(m) / (seq_t)40;
}
