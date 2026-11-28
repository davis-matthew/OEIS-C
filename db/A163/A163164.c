/*
 * A163164  Positions n such that A163163(n) is not prime.
 * https://oeis.org/A163164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th m >= 1 such that A163163(m) = sigma(m)+tau(m)-m is
 *            not prime; found by a linear search over m
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A163164_A163163_a(idx_t n)
{
    seq_t sigma = 1;
    seq_t tau   = 1;
    idx_t temp = n;

    for (idx_t p = 2; p <= temp / p; ++p) {
        if (temp % p == 0) {
            unsigned int exp = 0;
            seq_t sum_p = 1;
            seq_t pw = 1;
            while (temp % p == 0) {
                temp /= p;
                ++exp;
                pw = pw * (seq_t)p;
                sum_p = sum_p + pw;
            }
            sigma = sigma * sum_p;
            tau   = tau * (seq_t)(exp + 1);
        }
    }
    if (temp > 1) {
        sigma = sigma * ((seq_t)1 + (seq_t)temp);
        tau   = tau * (seq_t)2;
    }
    return sigma + tau - (seq_t)n;
}

static bool A163164_isprime(seq_t v)
{
    if (v < 2) return false;
    if (v < 4) return true;
    if (v % 2 == 0) return false;
    for (seq_t d = 3; d <= v / d; d += 2) {
        if (v % d == 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        ++m;
        if (!A163164_isprime(A163164_A163163_a(m))) ++count;
    }
    return (seq_t)m;
}
