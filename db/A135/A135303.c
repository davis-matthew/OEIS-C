/*
 * A135303  a(n) = phi(2*n+1)/(2*A003558(n)), where phi = A000010.
 * https://oeis.org/A135303
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = phi(2*n+1)/(2*A003558(n)), where A003558(n) = least m>0
 *            with 2^m == +-1 (mod 2n+1)
 * Range:     u8 n <= 4094, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A135303_phi(idx_t m)
{
    idx_t result = m;
    idx_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            result -= result / p;
        }
    }
    if (m > 1) result -= result / m;
    return result;
}

static idx_t A135303_order(idx_t n)
{
    idx_t mod_val = 2 * n + 1;
    idx_t q = 1;
    idx_t k;
    for (k = 1; ; ++k) {
        idx_t d = 2 * q;
        idx_t qn = (d > mod_val) ? (d - mod_val) : (mod_val - d);
        if (qn == 1) return k;
        q = qn;
    }
}

seq_t a(idx_t n)
{
    idx_t ph = A135303_phi(2 * n + 1);
    idx_t k = A135303_order(n);
    return (seq_t)(ph / (2 * k));
}
