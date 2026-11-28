/*
 * A146322  a(n) = A061039(n) mod 9.
 * https://oeis.org/A146322
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = A061039(n) mod 9, where A061039(n) = (n^2-9)/gcd(n^2-9,
 *            9*n^2)
 * Range:     u8 n <= 5, u16 n <= 86, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 4998 terms through n = 5000 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A061039_a(idx_t n)
{
    if (n < 3) return 0;
    seq_t nsq = (seq_t)n * (seq_t)n;
    seq_t num = nsq - 9;
    seq_t den = (seq_t)9 * nsq;
    seq_t g = gcd(num, den);
    return num / g;
}

seq_t a(idx_t n)
{
    return A061039_a(n) % 9;
}
