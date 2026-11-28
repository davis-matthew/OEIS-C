/*
 * A279349  a(1) = 1, for n > 1, if n is even, a(n) = A055938(a(n/2)),
 *          otherwise a(n) = A005187(a(A268674(n))).
 * https://oeis.org/A279349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, a(n) = A055938(a(n/2)) if n is even,
 *            otherwise a(n) = A005187(a(A268674(n)))
 * Range:     u8 n <= 28, u16 n <= 60, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

static unsigned a279349_pop(seq_t k)
{
    unsigned c = 0;
    while (k > 0) {
        if ((k & 1) != 0) c++;
        k >>= 1;
    }
    return c;
}

static seq_t A005187_a(seq_t m)
{
    seq_t result = 0;
    seq_t p = m;
    while (p > 0) {
        result += p;
        p >>= 1;
    }
    return result;
}

static seq_t a279349_count_members(seq_t x)
{
    seq_t lo = 0;
    seq_t hi = x / 2 + 64;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= (x + (seq_t)a279349_pop(mid)) / 2)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo + 1;
}

static seq_t A055938_a(seq_t m)
{
    seq_t x = 0;
    for (;;) {
        seq_t nx = m - 1 + a279349_count_members(x);
        if (nx == x) break;
        x = nx;
    }
    return x;
}

static bool a268674_ok(idx_t x, idx_t bound)
{
    for (idx_t d = 2; d < bound && d <= x; ++d)
        if (x % d == 0) return false;
    return true;
}

static bool a268674_isprime(idx_t x)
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
        if (a268674_ok(u, p)) ++c;

    idx_t q = p - 1;
    while (!a268674_isprime(q)) --q;

    idx_t cnt = 0, s = 0;
    while (cnt < c) {
        ++s;
        if (a268674_ok(s, q)) ++cnt;
    }
    return (seq_t)q * (seq_t)s;
}

static seq_t a279349_rec(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    if ((n & 1) == 0)
        return A055938_a(a279349_rec(n / 2));
    idx_t k = (idx_t)(unsigned long long)A268674_a(n);
    return A005187_a(a279349_rec(k));
}

seq_t a(idx_t n)
{
    return a279349_rec(n);
}
