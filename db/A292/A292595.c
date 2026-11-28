/*
 * A292595  a(n) = A000120(A292591(n)).
 * https://oeis.org/A292595
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, a(2) = 1, and for n > 1, a(n) = a(A285712(n)) + [1 ==
 *            (n mod 3)]
 * Range:     u8 n <= 1848, u16 n <= 8505, u32 n <= 8505, u64 n <= 8505,
 *            u128 n <= 8505, big any n
 * Validated: full, pass, 8505 terms through n = 8505 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A292595_is_prime(uint64_t x)
{
    if (x < 2) return 0;
    if (x < 4) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A292595_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A292595_is_prime(q)) return q;
    return 2;
}

/* A285712 */
static uint64_t A292595_parent(uint64_t n)
{
    if (n <= 1) return 0;
    if (n % 3 == 2) return (n + 1) / 3;
    uint64_t temp = 2ULL * n - 1ULL;
    uint64_t result = 1;
    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            uint64_t prev = A292595_prevprime(p);
            while (temp % p == 0) {
                temp /= p;
                result *= prev;
            }
        }
    }
    if (temp > 1) result *= A292595_prevprime(temp);
    return (result + 1) / 2;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t c = 0;
    while (m > 1) {
        if (m == 2) { c += 1; break; }
        if (m % 3 == 1) c++;
        m = A292595_parent(m);
    }
    return (seq_t)c;
}
