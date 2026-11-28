/*
 * A082127  Rounded base-3 logarithm of A082126(n).
 * https://oeis.org/A082127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(n) = round(log_3(A082126(n))); a(1..3) = 3. For n >= 4,
 *            A082126(n) = 3^e(n), so a(n) = e(n), where E(3) = 2, e(i) = E/2
 *            + 2 if E is even, e(i) = (E-1)/2 if E is odd, and E(i) = E(i-1)
 *            + e(i)
 * Range:     u8 n <= 14, u16 n <= 28, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n <= 3) return (seq_t)3;
    seq_t E = (seq_t)2;
    seq_t e = (seq_t)0;
    for (idx_t i = 4; i <= n; ++i) {
        if ((E % (seq_t)2) == 0)
            e = (E >> 1) + (seq_t)2;
        else
            e = (E - (seq_t)1) >> 1;
        E = E + e;
    }
    return e;
}
