/*
 * A269863  Permutation of natural numbers: a(1) = 1, a(A269360(n)) = 2*a(n),
 *          a(A250469(1+n)) = 1 + 2*a(n).
 * https://oeis.org/A269863
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for even n, a(n) = 2*a(A268674(n-1)); for odd n>1,
 *            a(n) = 1 + 2*a(A268674(n)-1)
 * Range:     u8 n <= 36, u16 n <= 509, u32 n <= 8629, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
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

static idx_t A268674_idx(idx_t n)
{
    while (n > 1 && (n & 1) == 0) n >>= 1;
    if (n <= 1) return 1;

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
    return q * s;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    if ((n & 1) == 0) {
        return (seq_t)2 * a(A268674_idx(n - 1));
    } else {
        return (seq_t)1 + (seq_t)2 * a(A268674_idx(n) - 1);
    }
}
