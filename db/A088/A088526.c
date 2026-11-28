/*
 * A088526  a(n) = A061017(n) - pi(n) - 1.
 * https://oeis.org/A088526
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A061017(n) - pi(n) - 1, where A061017(n) = min{k :
 *            Sum_{i=1..k} tau(i) >= n}; computed by direct summation and a
 *            sieve
 * Range:     i8 n <= 9998, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static idx_t A061017_tau(idx_t x)
{
    idx_t cnt = 1, t = x;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            cnt *= (e + 1);
        }
    }
    if (t > 1) cnt *= 2;
    return cnt;
}

static idx_t A088526_pi(idx_t n)
{
    if (n < 2) return 0;
    unsigned char *s = (unsigned char *)calloc((size_t)n + 1, 1);
    idx_t c = 0;
    for (idx_t i = 2; i <= n; ++i) {
        if (!s[i]) {
            ++c;
            if (i <= n / i)
                for (idx_t j = i * i; j <= n; j += i) s[j] = 1;
        }
    }
    free(s);
    return c;
}

seq_t a(idx_t n)
{
    idx_t k = 0, sum = 0;
    while (sum < n) {
        ++k;
        sum += A061017_tau(k);
    }
    return (seq_t)k - (seq_t)A088526_pi(n) - 1;
}
