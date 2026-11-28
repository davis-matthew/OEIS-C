/*
 * A269856  Permutation of natural numbers: a(1) = 0, a(2) = 1, a(2n) =
 *          A001969(1+a(n)), a(2n+1) = A000069(1+a(A268674(2n+1))).
 * https://oeis.org/A269856
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, a(2) = 1, a(2n) = A001969(1+a(n)), a(2n+1) =
 *            A000069(1+a(A268674(2n+1))); recursive evaluation
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 136, u64 n <= 312,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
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

static idx_t A268674_a(idx_t n)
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

static int A269856_parity(seq_t v)
{
    int par = 0;
    while (v > 0) {
        par ^= (int)(v & 1);
        v >>= 1;
    }
    return par;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    if (n % 2 == 0) {
        /* A001969(1+v) = 2(v+1) - (popcount(v) odd ? 1 : 2) */
        seq_t v = a(n / 2);
        seq_t r = (v + 1) * 2;
        return r - (A269856_parity(v) ? 1 : 2);
    } else {
        /* A000069(1+v) = 2v + (popcount(v) even ? 1 : 0) */
        seq_t v = a(A268674_a(n));
        seq_t r = v * 2;
        if (!A269856_parity(v)) r += 1;
        return r;
    }
}
