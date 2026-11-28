/*
 * A347382  a(n) = A252464(n) - A252464(A000593(n)).
 * https://oeis.org/A347382
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A252464(n) - A252464(A000593(n)), where A252464(1) = 0
 *            and A252464(n) = pi(lpf(n)) + bigomega(n) - 1 for n > 1; A000593
 *            is the sum of odd divisors
 * Range:     i8 n <= 728, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A347382_pi(uint64_t p)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)p + 1, 1);
    uint64_t cnt = 0;
    for (uint64_t i = 2; i <= p; i++) {
        if (!comp[i]) {
            cnt++;
            for (uint64_t j = i * i; j <= p && j >= i; j += i) comp[j] = 1;
        }
    }
    free(comp);
    return cnt;
}

static uint64_t A347382_A252464(uint64_t m)
{
    if (m <= 1) return 0;
    uint64_t k = 0, lpf = 1;
    for (uint64_t p = 2; p <= m / p; p++) {
        while (m % p == 0) {
            m /= p;
            k++;
            lpf = p;
        }
    }
    if (m > 1) {
        k++;
        lpf = m;
    }
    return A347382_pi(lpf) + k - 1;
}

static uint64_t A347382_oddsigma(uint64_t m)
{
    while (m && (m & 1) == 0) m >>= 1;
    uint64_t res = 1;
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            uint64_t term = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
                term += pw;
            }
            res *= term;
        }
    }
    if (m > 1) res *= (m + 1);
    return res;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    uint64_t s = A347382_oddsigma(x);
    return (seq_t)A347382_A252464(x) - (seq_t)A347382_A252464(s);
}
