/*
 * A129555  A054523 * A129372.
 * https://oeis.org/A129555
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = sum_{d | r/k, d odd} phi(r/(k*d)) if k | r, else 0
 *            (A054523 * A129372 as lower triangular matrices); a(n) is the
 *            n-th entry read by rows, 0-indexed
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A129555_phi(idx_t m) {
    idx_t result = m;
    for (idx_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            while (m % p == 0) m /= p;
            result -= result / p;
        }
    }
    if (m > 1) result -= result / m;
    return result;
}

seq_t a(idx_t n) {
    idx_t m = n + 1;
    idx_t r = 1;
    while (r * (r + 1) / 2 < m) ++r;
    idx_t k = m - (r - 1) * r / 2;
    if (r % k != 0) return (seq_t)0;
    idx_t q = r / k;
    seq_t sum = 0;
    for (idx_t d = 1; d * d <= q; d++) {
        if (q % d == 0) {
            idx_t e = q / d;
            if (d & 1) sum += (seq_t)A129555_phi(e);
            if (e != d && (e & 1)) sum += (seq_t)A129555_phi(d);
        }
    }
    return sum;
}
