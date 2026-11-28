/*
 * A127173  T(n,k) = A007427(n/k) if k divides n, T(n,k) = 0 otherwise.
 * https://oeis.org/A127173
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A007427(n/k) if k divides n, else 0; a(m) is the m-th
 *            entry of the triangle read by rows
 * Range:     i8 n <= 1275, i16 n <= 1275, i32 n <= 1275, i64 n <= 1275,
 *            i128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007427_a(idx_t n) {
    seq_t result = 1;
    idx_t m = n;
    int exp = 0;
    while (m % 2 == 0) {
        exp++;
        m /= 2;
    }
    if (exp >= 3) return 0;
    if (exp == 1) result *= -2;
    for (idx_t p = 3; p * p <= m; p += 2) {
        exp = 0;
        while (m % p == 0) {
            exp++;
            m /= p;
        }
        if (exp >= 3) return 0;
        if (exp == 1) result *= -2;
    }
    if (m > 1) result *= -2;
    return result;
}

seq_t a(idx_t n) {
    idx_t r = 1;
    while ((r * (r + 1)) / 2 < n)
        ++r;
    idx_t prev = (r * (r - 1)) / 2;
    idx_t c = n - prev;
    if (r % c != 0)
        return (seq_t)0;
    return A007427_a(r / c);
}
