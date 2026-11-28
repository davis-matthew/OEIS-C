/*
 * A345050  a(n) = A345048(n) - A345049(n).
 * https://oeis.org/A345050
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A345048(n) - A345049(n), where A345048(n) =
 *            A342001(n)*A051709(n) and A345049(n) = A173557(n)*A345001(n)
 * Range:     i8 n <= 12, i16 n <= 67, i32 n <= 67, i64 n <= 67, i128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static seq_t A345048_a342001(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;
    seq_t rad = (seq_t)1;
    seq_t result = (seq_t)0;
    idx_t t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            while (t % p == 0) t /= p;
            rad *= (seq_t)p;
        }
    }
    if (t > 1) rad *= (seq_t)t;

    t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            result += (seq_t)e * (rad / (seq_t)p);
        }
    }
    if (t > 1) result += rad / (seq_t)t;
    return result;
}

static seq_t A345048_a051709(idx_t n)
{
    seq_t sigma = (seq_t)1;
    seq_t phi = (seq_t)1;
    idx_t t = n;
    for (idx_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            seq_t pk = (seq_t)1;
            seq_t s = (seq_t)1;
            seq_t ph = (seq_t)1;
            while (t % p == 0) {
                t /= p;
                ph = (pk == (seq_t)1) ? (seq_t)(p - 1) : ph * (seq_t)p;
                pk *= (seq_t)p;
                s += pk;
            }
            sigma *= s;
            phi *= ph;
        }
    }
    if (t > 1) {
        sigma *= (seq_t)t + 1;
        phi *= (seq_t)t - 1;
    }
    return sigma + phi - (seq_t)2 * (seq_t)n;
}

static seq_t A345048_a(idx_t n)
{
    return A345048_a342001(n) * A345048_a051709(n);
}

static seq_t A345049_a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t sig = 1;
    seq_t der = 0;
    seq_t prodm = 1;
    uint64_t m = (uint64_t)n;

    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            seq_t term = 1, pw = 1;
            while (m % p == 0) {
                m /= p;
                ++e;
                pw *= (seq_t)p;
                term += pw;
            }
            sig *= term;
            der += (N / (seq_t)p) * (seq_t)e;
            prodm *= (seq_t)(p - 1);
        }
    }
    if (m > 1) {
        sig *= (seq_t)(m + 1);
        der += N / (seq_t)m;
        prodm *= (seq_t)(m - 1);
    }
    return prodm * (sig + der - (seq_t)2 * N);
}

seq_t a(idx_t n)
{
    return A345048_a(n) - A345049_a(n);
}
