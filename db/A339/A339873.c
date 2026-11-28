/*
 * A339873  a(n) = 1 + n - A143771(n).
 * https://oeis.org/A339873
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + n - A143771(n), where A143771(n) = gcd(k + n/k for
 *            all divisors k of n)
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65539, u64 n <= 65539,
 *            u128 n <= 65539, big any n
 * Validated: full, pass, 65538 terms through n = 65539 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static seq_t A143771_a(idx_t n)
{
    if (n == 0) {
        return 0;
    }
    seq_t g = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if ((n % i) == 0) {
            seq_t val = (seq_t)i + (seq_t)(n / i);
            if (g == 0) {
                g = val;
            } else {
                g = gcd(g, val);
            }
        }
    }
    return g;
}

seq_t a(idx_t n)
{
    return (seq_t)1 + (seq_t)n - A143771_a(n);
}
