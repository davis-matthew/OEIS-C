/*
 * A102576  Numbers m such that A100844(m) < 10*m.
 * https://oeis.org/A102576
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 such that A100844(m) < 10*m, i.e. some k with
 *            m < k < 10*m has k^2 containing m^2 as a decimal substring;
 *            found by direct search
 * Range:     u8 n <= 8, u16 n <= 17, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A102576_cond(seq_t m)
{
    seq_t s = m * m;
    seq_t p = 1;
    seq_t t = s;
    while (t != 0) { p *= 10; t /= 10; }
    seq_t lim = m * 10;
    for (seq_t k = m + 1; k < lim; ++k) {
        seq_t q = k * k;
        while (q >= s) {
            if (q % p == s) return true;
            q /= 10;
        }
    }
    return false;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t m = 0;
    while (count < n) {
        ++m;
        if (A102576_cond(m)) ++count;
    }
    return m;
}
