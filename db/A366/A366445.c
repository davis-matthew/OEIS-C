/*
 * A366445  Triangle read by rows: T(n,k) = A023900(n/k)*phi(k) if k divides
 *          n, T(n,k) = 0 otherwise (n >= 1, 1 <= k <= n).
 * https://oeis.org/A366445
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = A023900(n/k)*phi(k) if k | n, else 0; a(m) is the
 *            flattened triangle read by rows
 * Range:     i8 n <= 78, i16 n <= 78, i32 n <= 78, i64 n <= 78, i128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A023900_a(idx_t n)
{
    seq_t result = (seq_t)1;
    idx_t m = n;
    if (m % 2 == 0) {
        result = -result;
        while (m % 2 == 0) m /= 2;
    }
    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            result *= ((seq_t)1 - (seq_t)p);
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) result *= ((seq_t)1 - (seq_t)m);
    return result;
}

static seq_t phi_local(idx_t n)
{
    seq_t r = (seq_t)n;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            r = r / (seq_t)p * ((seq_t)p - 1);
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) r = r / (seq_t)m * ((seq_t)m - 1);
    return r;
}

seq_t a(idx_t m)
{
    idx_t n = (idx_t)((sqrt(8.0 * (double)m) - 1.0) / 2.0);
    if (n < 1) n = 1;
    while (n * (n + 1) / 2 < m) n++;
    while (n > 1 && (n - 1) * n / 2 >= m) n--;
    idx_t k = m - n * (n - 1) / 2;
    if (n % k != 0) return (seq_t)0;
    return A023900_a(n / k) * phi_local(k);
}
