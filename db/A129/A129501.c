/*
 * A129501  Triangle read by rows: A103994 * A115361 as infinite lower
 *          triangular matrices.
 * https://oeis.org/A129501
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = A317673(n/k) if k divides n, else 0; read by rows,
 *            where A317673(m) = (e+1)*(-1)^j if m = 2^e * (j distinct odd
 *            primes) is squarefree apart from 2, else 0
 * Range:     i8 n <= 1275, i16 n <= 1275, i32 n <= 1275, i64 n <= 1275,
 *            i128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A317673_f(idx_t m)
{
    unsigned e0 = 0;
    int k = 0;
    while ((m & 1ULL) == 0) { ++e0; m >>= 1; }
    for (idx_t d = 3; d <= m / d; d += 2) {
        if (m % d == 0) {
            unsigned ex = 0;
            do { m /= d; ++ex; } while (m % d == 0);
            if (ex >= 2) return (seq_t)0;
            ++k;
        }
    }
    if (m > 1) ++k;
    seq_t res = (seq_t)(e0 + 1);
    if (k & 1) res = -res;
    return res;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t r = 1, start = 0;           /* start = entries before row r */
    while (start + r < n) { start += r; ++r; }
    idx_t k = n - start;
    if (r % k != 0) return (seq_t)0;
    return A317673_f(r / k);
}
