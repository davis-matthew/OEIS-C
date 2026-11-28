/*
 * A127440  First differences of A008683.
 * https://oeis.org/A127440
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A008683(n+1) - A008683(n), where A008683 is the Moebius
 *            function mu(n)
 * Range:     i8 n <= 20000, i16 n <= 20000, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A127440_mu(idx_t n)
{
    if (n == 1) return (seq_t)1;

    idx_t tmp = n;
    int prime_cnt = 0;

    for (idx_t p = 2; p <= tmp / p; ++p) {
        if (tmp % p == 0) {
            ++prime_cnt;
            tmp /= p;
            if (tmp % p == 0) return (seq_t)0;
            while (tmp % p == 0) tmp /= p;
        }
    }

    if (tmp > 1) ++prime_cnt;

    return (prime_cnt & 1) ? (seq_t)(-1) : (seq_t)(1);
}

seq_t a(idx_t n)
{
    return A127440_mu(n + 1) - A127440_mu(n);
}
