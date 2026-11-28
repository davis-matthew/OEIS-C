/*
 * A174660  a(n) = 2^A158611(n) mod A002808(n).
 * https://oeis.org/A174660
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^A158611(n) mod A002808(n); A158611 = 0,1,primes;
 *            A002808 = composites (found by trial-division search)
 * Range:     u8 n <= 80, u16 n <= 80, u32 n <= 80, u64 n <= 80, u128 n <= 80,
 *            big any n
 * Validated: partial, pass, 80 terms through n = 80 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A174660_isp(uint64_t x) {
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0 || x % 3 == 0) return false;
    for (uint64_t i = 5; i <= x / i; i += 6)
        if (x % i == 0 || x % (i + 2) == 0) return false;
    return true;
}

static uint64_t A174660_A158611(uint64_t n) {
    if (n == 1) return 0;
    if (n == 2) return 1;
    uint64_t target = n - 2, count = 0, c = 1;
    for (;;) {
        ++c;
        if (A174660_isp(c) && ++count == target) return c;
    }
}

static uint64_t A174660_A002808(uint64_t n) {
    uint64_t count = 0, c = 3;
    for (;;) {
        ++c;
        if (!A174660_isp(c) && ++count == n) return c;
    }
}

/* overflow-safe (x*y) mod m via double-and-add */
static seq_t A174660_mulmod(seq_t x, seq_t y, seq_t m) {
    seq_t r = 0;
    x %= m;
    while (y > 0) {
        if (y & 1) {
            if (r >= m - x) r = r - (m - x); else r = r + x;
        }
        if (x >= m - x) x = x - (m - x); else x = x + x;
        y >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t e = A174660_A158611((uint64_t)n);
    seq_t m = (seq_t)A174660_A002808((uint64_t)n);
    seq_t result = (seq_t)1 % m;
    seq_t base = (seq_t)2 % m;
    while (e > 0) {
        if (e & 1) result = A174660_mulmod(result, base, m);
        base = A174660_mulmod(base, base, m);
        e >>= 1;
    }
    return result;
}
