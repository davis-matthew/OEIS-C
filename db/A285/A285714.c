/*
 * A285714  a(1) = 0; for n > 1, a(n) = 1 + a(A285712(n)).
 * https://oeis.org/A285714
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = 1 + a(A285712(n)), where A285712(n)
 *            = (n+1)/3 if n == 2 (mod 3), else (A064216(n)+1)/2
 * Range:     u8 n <= 810, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A285714_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x == 2) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A285714_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A285714_is_prime(q))
            return q;
    return 2;
}

static uint64_t A285714_A064216(uint64_t n)
{
    uint64_t t = 2ULL * n - 1ULL;
    if (t <= 1ULL)
        return 1;
    uint64_t temp = t;
    uint64_t result = 1;
    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            int e = 0;
            while (temp % p == 0) {
                temp /= p;
                e++;
            }
            uint64_t prev = A285714_prevprime(p);
            for (int i = 0; i < e; ++i)
                result *= prev;
        }
    }
    if (temp > 1ULL)
        result *= A285714_prevprime(temp);
    return result;
}

static uint64_t A285714_A285712(uint64_t n)
{
    if (n <= 1)
        return 0;
    if (n % 3 == 2)
        return (n + 1) / 3;
    return (A285714_A064216(n) + 1) / 2;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    unsigned long long cnt = 0;
    while (m > 1) {
        m = A285714_A285712(m);
        cnt++;
    }
    return (seq_t)cnt;
}
