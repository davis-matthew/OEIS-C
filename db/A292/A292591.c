/*
 * A292591  a(1) = 0, a(2) = 1; and for n > 2, a(n) = 2*a(A285712(n)) + [1 ==
 *          (n mod 3)].
 * https://oeis.org/A292591
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, a(2) = 1; for n > 2, a(n) = 2*a(A285712(n)) + [1 == (n
 *            mod 3)]
 * Range:     u8 n <= 14, u16 n <= 30, u32 n <= 69, u64 n <= 158,
 *            u128 n <= 366, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A292591_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x == 2) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A292591_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A292591_is_prime(q))
            return q;
    return 2;
}

static uint64_t A292591_A064216(uint64_t n)
{
    uint64_t t = 2ULL * n - 1ULL;
    if (t <= 1ULL)
        return 1;
    uint64_t temp = t;
    uint64_t result = 1;
    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            int exp = 0;
            while (temp % p == 0) {
                temp /= p;
                exp++;
            }
            uint64_t prev = A292591_prevprime(p);
            for (int i = 0; i < exp; ++i)
                result *= prev;
        }
    }
    if (temp > 1ULL)
        result *= A292591_prevprime(temp);
    return result;
}

static uint64_t A292591_A285712(uint64_t n)
{
    if (n <= 1)
        return 0;
    if (n % 3 == 2)
        return (n + 1) / 3;
    return (A292591_A064216(n) + 1) / 2;
}

seq_t a(idx_t n)
{
    static uint64_t stack[100000];
    size_t count = 0;
    uint64_t m = (uint64_t)n;
    while (m > 2) {
        stack[count++] = m;
        m = A292591_A285712(m);
    }
    seq_t r = (seq_t)(m == 2 ? 1 : 0);
    while (count > 0) {
        --count;
        r = r * 2 + (seq_t)((stack[count] % 3 == 1) ? 1 : 0);
    }
    return r;
}
