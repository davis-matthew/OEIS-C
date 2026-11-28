/*
 * A122387  Smallest m such that A122385(m) = n.
 * https://oeis.org/A122387
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m such that A122385(m) = n; found by search over
 *            m >= n, where A122385(m) = least k with (m^2 mod k) = (k^2 mod
 *            m)
 * Range:     u8 n <= 16, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    for (idx_t m = n; ; ++m) {
        idx_t mm = m * m;
        for (idx_t k = 1; k <= n; ++k) {
            if (mm % k == (k * k) % m) {
                /* k is A122385(m) (the first match) */
                if (k == n) return (seq_t)m;
                break;
            }
        }
    }
}
