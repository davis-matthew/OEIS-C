/*
 * A292594  a(n) = A000120(A292590(n)).
 * https://oeis.org/A292594
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = A079978(n) + a(A285712(n)), where
 *            A285712(n) = (n+1)/3 if n == 2 (mod 3), else (A064216(n)+1)/2
 * Range:     u8 n <= 1811, u16 n <= 8505, u32 n <= 8505, u64 n <= 8505,
 *            u128 n <= 8505, big any n
 * Validated: full, pass, 8505 terms through n = 8505 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A292594_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x < 4) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A292594_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A292594_is_prime(q)) return q;
    return 2;
}

/* A064216: replace each prime factor of 2n-1 by the previous prime */
static uint64_t A292594_A064216(uint64_t n)
{
    uint64_t t = 2 * n - 1;
    uint64_t res = 1;
    if (t <= 1) return 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        while (t % p == 0) {
            t /= p;
            res *= A292594_prevprime(p);
        }
    }
    if (t > 1) res *= A292594_prevprime(t);
    return res;
}

static uint64_t A292594_next(uint64_t n)
{
    if (n % 3 == 2) return (n + 1) / 3;
    return (A292594_A064216(n) + 1) / 2;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    unsigned long long c = 0;
    while (m > 1) {
        if (m % 3 == 0) ++c;
        m = A292594_next(m);
    }
    return (seq_t)c;
}
