/*
 * A254044  a(1) = 1, for n>1: a(n) = a(A253889(n)) + (1 if n is of the form
 *          3n or 3n+1, otherwise 0).
 * https://oeis.org/A254044
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000120(A064216(n)), binary weight of A064216(n);
 *            A064216(n) = A064989(2n-1) replaces each p^e by prevprime(p)^e
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static bool a254044_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t a254044_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !a254044_isp(q)) --q;
    return q < 2 ? 2 : q;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    uint64_t t = 2ULL * (uint64_t)n - 1ULL;
    uint64_t m = 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pr = a254044_prevp(p);
            while (t % p == 0) {
                t /= p;
                m *= pr;
            }
        }
    }
    if (t > 1) m *= a254044_prevp(t);

    seq_t c = 0;
    while (m) {
        c += (seq_t)(m & 1);
        m >>= 1;
    }
    return c;
}
