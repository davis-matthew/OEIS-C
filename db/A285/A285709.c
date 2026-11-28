/*
 * A285709  a(n) = A000010(n) - A285699(n).
 * https://oeis.org/A285709
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = A000010(n) - A285699(n); A285699(1)=1, A285699(n) = n -
 *            A079277(n) for n>1, where A079277(n) is the largest k<n with
 *            rad(k) | n (found by downward search)
 * Range:     i8 n <= 220, i16 n <= 10000, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static seq_t A000010_a(idx_t n)
{
    seq_t result = 1;
    idx_t m = n;
    idx_t p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            m /= p;
            result *= (seq_t)(p - 1);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)p;
            }
        }
    }
    if (m > 1)
        result *= (seq_t)(m - 1);
    return result;
}

static idx_t A079277_a(idx_t n)
{
    idx_t primes[64];
    idx_t pcount = 0;
    idx_t tmp = n;
    idx_t p;

    for (p = 2; p <= tmp / p; ++p) {
        if (tmp % p == 0) {
            primes[pcount++] = p;
            while (tmp % p == 0) tmp /= p;
        }
    }
    if (tmp > 1)
        primes[pcount++] = tmp;

    for (idx_t k = n - 1; k > 0; --k) {
        idx_t v = k;
        for (idx_t i = 0; i < pcount; ++i) {
            idx_t q = primes[i];
            while (v % q == 0) v /= q;
        }
        if (v == 1)
            return k;
    }
    return 1;
}

static seq_t A285699_a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    return (seq_t)(n - A079277_a(n));
}

seq_t a(idx_t n)
{
    return A000010_a(n) - A285699_a(n);
}
