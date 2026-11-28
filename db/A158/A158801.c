/*
 * A158801  a(n) = A145444(n) - A145501(n).
 * https://oeis.org/A158801
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A145444(n) - A145501(n); both multiplicative, equal on
 *            odd prime powers (e+1)(e+2)/2, so a(n) = (6e-10 if e>=2 else 0)
 *            * prod_{odd p^k || n} (k+1)(k+2)/2, where e = v2(n)
 * Range:     u8 n <= 1439, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t m = n;
    idx_t e = 0;
    while ((m & 1) == 0) { m >>= 1; ++e; }
    if (e < 2) return 0;
    seq_t result = (seq_t)(6 * e - 10);
    for (idx_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            idx_t k = 0;
            while (m % p == 0) { m /= p; ++k; }
            result *= ((seq_t)(k + 1) * (seq_t)(k + 2)) / 2;
        }
    }
    if (m > 1) result *= 3;
    return result;
}
