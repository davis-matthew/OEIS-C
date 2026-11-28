/*
 * A300822  Möbius transform of A300222.
 * https://oeis.org/A300822
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = Sum_{d|n} moebius(n/d)*A300222(d), where A300222(m) is m
 *            in base 3 with each digit 1 replaced by 0
 * Range:     i8 n <= 162, i16 n <= 39366, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A300822_f(idx_t n)
{
    seq_t result = 0;
    seq_t p3 = 1;
    while (n > 0) {
        idx_t digit = n % 3;
        n /= 3;
        if (digit == 2)
            result += (seq_t)2 * p3;
        p3 *= (seq_t)3;
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t pr[20];
    int k = 0;
    idx_t m = n;
    idx_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            pr[k++] = p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) pr[k++] = m;

    seq_t total = 0;
    unsigned long mask;
    for (mask = 0; mask < (1UL << k); mask++) {
        idx_t e = 1;
        int bits = 0;
        int i;
        for (i = 0; i < k; i++) {
            if (mask & (1UL << i)) {
                e *= pr[i];
                bits++;
            }
        }
        seq_t v = A300822_f(n / e);
        if (bits & 1) total -= v;
        else total += v;
    }
    return total;
}
