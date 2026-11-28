/*
 * A364295  Numbers k such that A292943(k) = A292944(k).
 * https://oeis.org/A364295
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A292943(k) = A292944(k); found by direct
 *            search over k
 * Range:     u8 n <= 25, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool s364295_isprime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

static uint64_t s364295_prevprime(uint64_t p)
{
    uint64_t q = p - 1;
    while (!s364295_isprime(q)) --q;
    return q;
}

static uint64_t s364295_step(uint64_t n)
{
    if (n == 1) return 1;
    if ((n & 1) == 0) return n >> 1;
    uint64_t m = n, result = 1;
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            uint64_t base = s364295_prevprime(p);
            while (m % p == 0) {
                m /= p;
                result *= base;
            }
        }
    }
    if (m > 1) result *= s364295_prevprime(m);
    return result;
}

/* A292943 in uint64; returns false if it would not fit in 64 bits */
static bool s364295_A292943(uint64_t n, uint64_t *out)
{
    uint64_t x = n, res = 0;
    unsigned depth = 0;
    while (x > 1) {
        if (x % 6 == 3) {
            if (depth >= 64) return false;
            res |= ((uint64_t)1 << depth);
        }
        depth++;
        x = s364295_step(x);
    }
    *out = res;
    return true;
}

static int s364295_msb(uint64_t n)
{
    int pos = 0;
    while (n >>= 1) ++pos;
    return pos;
}

static uint64_t s364295_A292944(uint64_t n)
{
    if (n <= 1) return 0;
    int m = s364295_msb(n);
    uint64_t temp = n & ~((uint64_t)1 << m);
    if (temp == 0) return 0;
    int s = s364295_msb(temp);
    uint64_t result = 0;
    for (int i = 0; i < m; ++i) {
        if (((n >> i) & 1u) == 0) continue;
        if (i == s) {
            result |= ((uint64_t)1 << i);
        } else if (((n >> (i + 1)) & 1u) == 0) {
            result |= ((uint64_t)1 << i);
        }
    }
    return result;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n) {
        ++k;
        uint64_t v;
        if (!s364295_A292943(k, &v)) continue;
        if (v == s364295_A292944(k)) ++count;
    }
    return (seq_t)k;
}
