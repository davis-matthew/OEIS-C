/*
 * A292245  Base-2 expansion of a(n) encodes the steps where numbers of the
 *          form 3k+1 are encountered when map x -> A253889(x) is iterated
 *          down to 1, starting from x=n.
 * https://oeis.org/A292245
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; a(n) = 2*a(A253889(n)) + [n == 1 (mod 3)] for n > 1
 * Range:     u8 n <= 131, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static bool A292245_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A292245_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !A292245_isp(q)) --q;
    return q < 2 ? 2 : q;
}

static uint64_t A292245_nextp(uint64_t p)
{
    uint64_t q = p + 1;
    while (!A292245_isp(q)) ++q;
    return q;
}

/* A253889(n) = A048673(floor(A064216(n)/2)) */
static uint64_t A292245_A253889(uint64_t n)
{
    if (n <= 1) return 1;

    uint64_t t = 2ULL * n - 1ULL;
    uint64_t m = 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pr = A292245_prevp(p);
            while (t % p == 0) {
                t /= p;
                m *= pr;
            }
        }
    }
    if (t > 1) m *= A292245_prevp(t);

    uint64_t k = m / 2;
    if (k <= 1) return 1;

    uint64_t prod = 1;
    uint64_t r = k;
    for (uint64_t p = 2; p <= r / p; p += (p == 2 ? 1 : 2)) {
        if (r % p == 0) {
            uint64_t np = A292245_nextp(p);
            while (r % p == 0) {
                r /= p;
                prod *= np;
            }
        }
    }
    if (r > 1) prod *= A292245_nextp(r);

    return (prod + 1) / 2;
}

seq_t a(idx_t n)
{
    unsigned char bits[4096];
    size_t cnt = 0;
    uint64_t x = (uint64_t)n;

    while (x > 1 && cnt < 4096) {
        bits[cnt++] = (unsigned char)(x % 3 == 1);
        x = A292245_A253889(x);
    }

    seq_t res = (seq_t)1;
    while (cnt > 0) {
        --cnt;
        res = res * 2 + (seq_t)bits[cnt];
    }
    return res;
}
