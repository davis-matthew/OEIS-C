/*
 * A292590  a(1) = 0; and for n > 1, a(n) = 2*a(A285712(n)) + [0 == (n mod
 *          3)].
 * https://oeis.org/A292590
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; a(n) = 2*a(A285712(n)) + [n mod 3 == 0] for n > 1
 * Range:     u8 n <= 15, u16 n <= 33, u32 n <= 74, u64 n <= 165,
 *            u128 n <= 369, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A285712_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x == 2) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A285712_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A285712_is_prime(q))
            return q;
    return 2;
}

static seq_t A285712_A064216(idx_t n)
{
    uint64_t t = 2ULL * (uint64_t)n - 1ULL;
    if (t <= 1ULL)
        return (seq_t)1;
    uint64_t temp = t;
    seq_t result = 1;
    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            int exp = 0;
            while (temp % p == 0) {
                temp /= p;
                exp++;
            }
            uint64_t prev = A285712_prevprime(p);
            for (int i = 0; i < exp; ++i)
                result *= (seq_t)prev;
        }
    }
    if (temp > 1ULL) {
        result *= (seq_t)A285712_prevprime(temp);
    }
    return result;
}

static idx_t A285712_a(idx_t n)
{
    if (n <= 1)
        return 0;
    if (n % 3 == 2)
        return (n + 1) / 3;
    seq_t v = A285712_A064216(n);
    return (idx_t)((v + 1) / 2);
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;
    seq_t r = a(A285712_a(n));
    return r * 2 + (seq_t)((n % 3) == 0 ? 1 : 0);
}
