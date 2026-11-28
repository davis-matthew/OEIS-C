/*
 * A278484  Main diagonal of A278482.
 * https://oeis.org/A278484
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000960(n+1) - 1, where A000960(m) starts from m^2 and
 *            successively rounds down to a strictly lower multiple of m-1,
 *            m-2, ..., 1
 * Range:     u8 n <= 14, u16 n <= 254, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n + 1;
    seq_t result = m * m;

    for (seq_t divisor = m - 1; divisor > 0; divisor--) {
        seq_t quotient = result / divisor;
        if (result % divisor == 0) {
            quotient--;
        }
        result = quotient * divisor;
    }

    return result - 1;
}
