/*
 * A145215  a(n) is the minimal prime of the form 4k+1 for which s=A008784(n)
 *          is the minimal positive integer such that
 *          s*a(n)-floor(sqrt(s*a(n)))^2 is a square.
 * https://oeis.org/A145215
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least prime p == 1 (mod 4) such that the least s>=1 with
 *            s*p - floor(sqrt(s*p))^2 a square equals A008784(n); found by
 *            search
 * Range:     u8 n <= 2, u16 n <= 13, u32 n <= 28, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 28 (2026-11-21)
 * Helpers:   is_prime_u64, is_square_u64, isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_u64.h"
#include "../utils/is_square_u64.h"
#include "../utils/is_prime_u64.h"

static bool a145215_good(uint64_t x)
{
    if ((x & 1ULL) == 0) {
        x >>= 1;
        if ((x & 1ULL) == 0) return false;
    }
    uint64_t t = x;
    for (uint64_t d = 3; d * d <= t; d += 2) {
        if (t % d == 0) {
            if ((d & 3ULL) != 1ULL) return false;
            while (t % d == 0) t /= d;
        }
    }
    if (t > 1 && (t & 3ULL) != 1ULL) return false;
    return true;
}

static bool a145215_works(uint64_t s, uint64_t p)
{
    uint64_t v = s * p;
    uint64_t m = isqrt_u64(v);
    return is_square_u64(v - m * m);
}

seq_t a(idx_t n)
{
    static seq_t cache[64];
    static bool have[64];
    if (n < 64 && have[n]) return cache[n];

    uint64_t target = 0;
    idx_t cnt = 0;
    uint64_t x = 0;
    while (cnt < n) {
        ++x;
        if (a145215_good(x)) ++cnt;
    }
    target = x;

    uint64_t p;
    for (p = 5;; p += 4) {
        if (!is_prime_u64(p)) continue;
        bool ok = true;
        for (uint64_t s = 1; s < target; s++) {
            if (a145215_works(s, p)) { ok = false; break; }
        }
        if (!ok) continue;
        if (a145215_works(target, p)) break;
    }
    if (n < 64) { cache[n] = (seq_t)p; have[n] = true; }
    return (seq_t)p;
}
