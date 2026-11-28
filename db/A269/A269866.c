/*
 * A269866  Permutation of natural numbers: a(1) = 1, a(2n) = 2*a(n), a(2n+1)
 *          = 1 + 2*a(A268674(2n+1)-1).
 * https://oeis.org/A269866
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(2n)=2*a(n), a(2n+1)=1+2*a(A268674(2n+1)-1); A268674
 *            computed by counting/search
 * Range:     u8 n <= 108, u16 n <= 4558, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A268674_ok(idx_t x, idx_t bound)
{
    for (idx_t d = 2; d < bound && d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static bool A268674_isprime(idx_t x)
{
    if (x < 2) return false;
    for (idx_t d = 2; d * d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static seq_t A268674_a(idx_t n)
{
    while (n > 1 && (n & 1) == 0) n >>= 1;
    if (n <= 1) return (seq_t)1;

    idx_t p = n;
    for (idx_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) { p = d; break; }
    idx_t t = n / p;

    idx_t c = 0;
    for (idx_t u = 1; u <= t; ++u)
        if (A268674_ok(u, p)) ++c;

    idx_t q = p - 1;
    while (!A268674_isprime(q)) --q;

    idx_t cnt = 0, s = 0;
    while (cnt < c) {
        ++s;
        if (A268674_ok(s, q)) ++cnt;
    }
    return (seq_t)q * (seq_t)s;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    if ((n & 1) == 0) return (seq_t)2 * a(n >> 1);
    idx_t m = (idx_t)A268674_a(n) - 1;
    return (seq_t)1 + (seq_t)2 * a(m);
}
