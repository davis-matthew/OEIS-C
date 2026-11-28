/*
 * A292244  Base-2 expansion of a(n) encodes the steps where multiples of 3
 *          are encountered when map x -> A253889(x) is iterated down to 1,
 *          starting from x=n.
 * https://oeis.org/A292244
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A291770(A292243(n)); equivalently bit k of a(n) is 1 iff
 *            the k-th iterate of x -> A253889(x), starting at x=n (k=0) and
 *            ending at 1, is a multiple of 3
 * Range:     u8 n <= 386, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static bool A253889_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A253889_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !A253889_isp(q)) --q;
    return q < 2 ? 2 : q;
}

static uint64_t A253889_nextp(uint64_t p)
{
    uint64_t q = p + 1;
    while (!A253889_isp(q)) ++q;
    return q;
}

static uint64_t A253889_step(uint64_t n)
{
    if (n <= 1) return 1;

    uint64_t t = 2ULL * n - 1ULL;
    uint64_t m = 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pr = A253889_prevp(p);
            while (t % p == 0) {
                t /= p;
                m *= pr;
            }
        }
    }
    if (t > 1) m *= A253889_prevp(t);

    uint64_t k = m / 2;
    if (k <= 1) return 1;

    uint64_t prod = 1;
    uint64_t r = k;
    for (uint64_t p = 2; p <= r / p; p += (p == 2 ? 1 : 2)) {
        if (r % p == 0) {
            uint64_t np = A253889_nextp(p);
            while (r % p == 0) {
                r /= p;
                prod *= np;
            }
        }
    }
    if (r > 1) prod *= A253889_nextp(r);

    return (prod + 1) / 2;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    seq_t result = 0;
    unsigned limit = (sizeof(seq_t) <= 16) ? (unsigned)(sizeof(seq_t) * 8) : 100000u;
    unsigned step = 0;
    while (x > 1) {
        if (x % 3 == 0 && step < limit)
            result |= ((seq_t)1 << step);
        x = A253889_step(x);
        ++step;
    }
    return result;
}
