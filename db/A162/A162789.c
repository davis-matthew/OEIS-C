/*
 * A162789  a(n) = A162529(n)/9.
 * https://oeis.org/A162789
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = prime(n-4) for n > 13 (prime(1)=2); the first 13 terms
 *            are found by a direct search: m such that 9*m has largest
 *            divisor <= sqrt(9*m) equal to 9
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A162789_isp(unsigned long long x) {
    if (x < 2) return false;
    for (unsigned long long d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

static bool A162789_ok(unsigned long long m) {
    unsigned long long k = 9 * m;
    for (unsigned long long d = 10; d * d <= k; d++)
        if (k % d == 0) return false;
    return k >= 81;
}

seq_t a(idx_t n) {
    if (n <= 13) {
        unsigned long long cnt = 0, m = 8;
        while (cnt < (unsigned long long)n) {
            m++;
            if (A162789_ok(m)) cnt++;
        }
        return (seq_t)m;
    }
    unsigned long long target = (unsigned long long)n - 4;
    unsigned long long cnt = 0, x = 1;
    while (cnt < target) {
        x++;
        if (A162789_isp(x)) cnt++;
    }
    return (seq_t)x;
}
