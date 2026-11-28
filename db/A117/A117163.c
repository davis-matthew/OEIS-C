/*
 * A117163  Column 2 of triangle A117162; equals the Moebius transform of
 *          A008683 (column 1 of A117162) preceded by a zero.
 * https://oeis.org/A117163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{d|n} mu(n/d)*c(d), with c(1) = 0 and c(d) = mu(d-1)
 *            for d >= 2 (mu = A008683)
 * Range:     i8 n <= 102, i16 n <= 102, i32 n <= 102, i64 n <= 102,
 *            i128 n <= 102, big any n
 * Validated: partial, pass, 102 terms through n = 102 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A008683_a(idx_t n)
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

static seq_t A117163_c(idx_t d)
{
    if (d < 2) return (seq_t)0;
    return A008683_a(d - 1);
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t i = 1; i <= n / i; ++i) {
        if (n % i == 0) {
            idx_t j = n / i;
            /* d = i, n/d = j */
            seq_t m = A008683_a(j);
            if (m != 0) s += m * A117163_c(i);
            if (j != i) {
                /* d = j, n/d = i */
                m = A008683_a(i);
                if (m != 0) s += m * A117163_c(j);
            }
        }
    }
    return s;
}
