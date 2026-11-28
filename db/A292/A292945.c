/*
 * A292945  Base-2 expansion of a(n) encodes the steps where numbers of the
 *          form 6k+5 are encountered when map x -> A252463(x) is iterated
 *          down to 1, starting from x=n.
 * https://oeis.org/A292945
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, and for n > 1, a(n) = 2*a(A252463(n)) + [n == 5 (mod
 *            6)]
 * Range:     u8 n <= 30, u16 n <= 66, u32 n <= 148, u64 n <= 330,
 *            u128 n <= 738, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A292945_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A292945_prevprime(uint64_t p)
{
    uint64_t q = p - 1;
    while (!A292945_isprime(q)) --q;
    return q;
}

/* A252463 step */
static uint64_t A292945_step(uint64_t n)
{
    if (n == 1) return 1;
    if ((n & 1u) == 0) return n >> 1;
    uint64_t m = n, r = 1;
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            uint64_t b = A292945_prevprime(p);
            while (m % p == 0) { m /= p; r *= b; }
        }
    }
    if (m > 1) r *= A292945_prevprime(m);
    return r;
}

seq_t a(idx_t n)
{
    seq_t res = 0;
    seq_t pw = 1;
    uint64_t x = (uint64_t)n;
    while (x > 1) {
        if (x % 6 == 5)
            res += pw;
        pw *= 2;
        x = A292945_step(x);
    }
    return res;
}
