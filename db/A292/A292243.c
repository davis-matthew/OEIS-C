/*
 * A292243  a(1) = 1; for n > 1, a(n) = 3*a(A253889(n)) + (n mod 3).
 * https://oeis.org/A292243
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 1; for n > 1, a(n) = 3*a(A253889(n)) + (n mod 3)
 * Range:     u8 n <= 20, u16 n <= 516, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static bool a292243_isp(uint64_t x)
{
    if (x < 2) return false;
    if (x < 4) return true;
    if ((x & 1) == 0) return false;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t a292243_prevp(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !a292243_isp(q)) --q;
    return q < 2 ? 2 : q;
}

static uint64_t a292243_nextp(uint64_t p)
{
    uint64_t q = p + 1;
    while (!a292243_isp(q)) ++q;
    return q;
}

/* A253889 computed in uint64_t (value is smaller than n) */
static uint64_t A253889_a(uint64_t n)
{
    if (n <= 1) return 1;

    uint64_t t = 2ULL * n - 1ULL;
    uint64_t m = 1;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) {
            uint64_t pr = a292243_prevp(p);
            while (t % p == 0) {
                t /= p;
                m *= pr;
            }
        }
    }
    if (t > 1) m *= a292243_prevp(t);

    uint64_t k = m / 2;
    if (k <= 1) return 1;

    uint64_t prod = 1;
    uint64_t r = k;
    for (uint64_t p = 2; p <= r / p; p += (p == 2 ? 1 : 2)) {
        if (r % p == 0) {
            uint64_t np = a292243_nextp(p);
            while (r % p == 0) {
                r /= p;
                prod *= np;
            }
        }
    }
    if (r > 1) prod *= a292243_nextp(r);

    return (prod + 1) / 2;
}

seq_t a(idx_t n)
{
    unsigned char digs[2048];
    int cnt = 0;
    uint64_t x = (uint64_t)n;
    while (x > 1 && cnt < 2048) {
        digs[cnt++] = (unsigned char)(x % 3);
        x = A253889_a(x);
    }
    seq_t res = (seq_t)1;
    for (int i = cnt - 1; i >= 0; --i) {
        res = res * 3 + (seq_t)digs[i];
    }
    return res;
}
