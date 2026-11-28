/*
 * A134586  a(n) = a(n-1) + A007954(n-1) if a(n-1) is odd, otherwise a(n) =
 *          a(n-1) / 2.
 * https://oeis.org/A134586
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = a(n-1) + A007954(n-1) if a(n-1) is odd, else a(n-1)/2;
 *            a(1) = 1
 * Range:     u8 n <= 69, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007954_a(idx_t n)
{
    if (n == 0) {
        return 0;
    }
    seq_t result = 1;
    idx_t temp = n;
    while (temp > 0) {
        seq_t digit = (seq_t)(temp % 10);
        result *= digit;
        temp /= 10;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = 1;
    for (idx_t k = 2; k <= n; k++) {
        if ((v & 1) == 1) {
            v = v + A007954_a(k - 1);
        } else {
            v = v / 2;
        }
    }
    return v;
}
