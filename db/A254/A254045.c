/*
 * A254045  a(1) = 0, for n > 1: a(n) = a(A253889(n)) + floor((n modulo 3)/2).
 * https://oeis.org/A254045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A080791(A064216(n)); A064216(n) replaces each p^e in 2n-1
 *            by prevprime(p)^e; A080791(m) = number of nonleading zeros in
 *            binary m
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a254045_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t a254045_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !a254045_isp(q)) --q;
    return q < 2 ? 2 : q;
}

seq_t a(idx_t n)
{
    uint64_t t = 2ULL * (uint64_t)n - 1ULL;
    uint64_t m = 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pr = a254045_prevp(p);
            while (t % p == 0) {
                t /= p;
                m *= pr;
            }
        }
    }
    if (t > 1) m *= a254045_prevp(t);

    unsigned len = 0, pop = 0;
    uint64_t x = m;
    while (x) {
        ++len;
        pop += (unsigned)(x & 1);
        x >>= 1;
    }
    return (seq_t)(len - pop);
}
