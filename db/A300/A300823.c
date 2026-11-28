/*
 * A300823  Difference between A244042 and its Möbius transform.
 * https://oeis.org/A300823
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = A244042(n) - Sum_{d|n} mu(n/d)*A244042(d) = -Sum_{d|n,
 *            d<n} mu(n/d)*A244042(d)
 * Range:     i8 n <= 189, i16 n <= 43809, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A300823_t3(idx_t n)
{
    int digits[50];
    int cnt = 0;
    idx_t temp = n;
    while (temp > 0) {
        digits[cnt++] = (int)(temp % 3);
        temp /= 3;
    }
    seq_t result = 0;
    for (int i = cnt - 1; i >= 0; --i) {
        int d = digits[i];
        if (d == 2) d = 0;
        result = result * 3 + (seq_t)d;
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t pr[20];
    int k = 0;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            pr[k++] = p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) pr[k++] = m;

    seq_t total = 0;
    for (unsigned long mask = 1; mask < (1UL << k); mask++) {
        idx_t e = 1;
        int bits = 0;
        for (int i = 0; i < k; i++) {
            if (mask & (1UL << i)) {
                e *= pr[i];
                bits++;
            }
        }
        seq_t v = A300823_t3(n / e);
        /* a(n) = -sum over e>1 of mu(e)*A244042(n/e) */
        if (bits & 1) total += v;
        else total -= v;
    }
    return total;
}
