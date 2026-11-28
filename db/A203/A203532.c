/*
 * A203532  v(n+1)/v(n), where v=A203530.
 * https://oeis.org/A203532
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{i=1..n} (c(i) + c(n+1)), c = A002808 (composite
 *            numbers); equals v(n+1)/v(n) for v = A203530
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 12, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A203532_composite(idx_t m)
{
    if (m < 4) return false;
    for (idx_t d = 2; d * d <= m; ++d)
        if (m % d == 0) return true;
    return false;
}

seq_t a(idx_t n)
{
    idx_t cnt = 0, last = 0;
    for (idx_t m = 4; cnt < n + 1; ++m) {
        if (A203532_composite(m)) { ++cnt; last = m; }
    }
    seq_t result = (seq_t)1;
    cnt = 0;
    for (idx_t m = 4; cnt < n; ++m) {
        if (A203532_composite(m)) {
            ++cnt;
            result *= ((seq_t)m + (seq_t)last);
        }
    }
    return result;
}
