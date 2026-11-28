/*
 * A253894  a(1) = 1, for n > 1, a(n) = 1 + a(A253889(n)).
 * https://oeis.org/A253894
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, for n > 1, a(n) = 1 + a(A253889(n)); computed by
 *            iterating A253889 until reaching 1
 * Range:     u8 n <= 8192, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A253894_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t A253894_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !A253894_isp(q)) --q;
    return q < 2 ? 2 : q;
}

static uint64_t A253894_nextp(uint64_t p)
{
    uint64_t q = p + 1;
    while (!A253894_isp(q)) ++q;
    return q;
}

static uint64_t A253894_step(uint64_t n)
{
    if (n <= 1) return 1;
    uint64_t t = 2ULL * n - 1ULL;
    uint64_t m = 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pr = A253894_prevp(p);
            while (t % p == 0) {
                t /= p;
                m *= pr;
            }
        }
    }
    if (t > 1) m *= A253894_prevp(t);

    uint64_t k = m / 2;
    if (k <= 1) return 1;

    uint64_t prod = 1;
    uint64_t r = k;
    for (uint64_t p = 2; p <= r / p; p += (p == 2 ? 1 : 2)) {
        if (r % p == 0) {
            uint64_t np = A253894_nextp(p);
            while (r % p == 0) {
                r /= p;
                prod *= np;
            }
        }
    }
    if (r > 1) prod *= A253894_nextp(r);
    return (prod + 1) / 2;
}

seq_t a(idx_t n)
{
    uint64_t x = (uint64_t)n;
    unsigned long long count = 1;
    while (x > 1) {
        x = A253894_step(x);
        ++count;
    }
    return (seq_t)count;
}
