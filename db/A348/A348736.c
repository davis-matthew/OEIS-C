/*
 * A348736  a(n) = n - A326042(n), where A326042(n) =
 *          A064989(sigma(A003961(n))).
 * https://oeis.org/A348736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = n - A064989(sigma(A003961(n))), with A064989
 *            multiplicative, a(2^e)=1, a(p^e)=prevprime(p)^e
 * Range:     i8 n <= 26, i16 n <= 1023, i32 n <= 20000, i64 n <= 20000,
 *            i128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static bool A348736_isprime(seq_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (seq_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static seq_t A348736_prevprime(seq_t p)
{
    seq_t y = p - 1;
    while (y > 2 && !A348736_isprime(y)) --y;
    return y;
}

/* A064989 of a positive value m */
static seq_t A348736_A064989(seq_t m)
{
    seq_t result = 1;
    while ((m & 1) == 0) m >>= 1;
    for (seq_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            seq_t q = A348736_prevprime(p);
            while (m % p == 0) {
                m /= p;
                result *= q;
            }
        }
    }
    if (m > 1) result *= A348736_prevprime(m);
    return result;
}

static uint64_t A348736_nextprime(uint64_t p)
{
    for (uint64_t y = p + 1;; ++y) {
        bool ok = (y >= 2);
        for (uint64_t d = 2; d * d <= y; ++d)
            if (y % d == 0) { ok = false; break; }
        if (ok) return y;
    }
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t res = 1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            int e = 0;
            while (m % p == 0) { m /= p; ++e; }
            seq_t q = (seq_t)A348736_nextprime(p);
            /* sigma(q^e) = 1 + q + ... + q^e */
            seq_t s = 1, pw = 1;
            for (int k = 0; k < e; ++k) { pw *= q; s += pw; }
            res *= A348736_A064989(s);
        }
    }
    if (m > 1) {
        seq_t q = (seq_t)A348736_nextprime(m);
        res *= A348736_A064989(q + 1);
    }
    return (seq_t)n - res;
}
