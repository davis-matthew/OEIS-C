/*
 * A056836  Distinct values of sequence obtained when LCM is applied to
 *          initial segments of sequence A024619 union {1}.
 * https://oeis.org/A056836
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value of lcm(1, A024619(1..k)), k >= 0;
 *            computed by scanning non-prime-powers m and tracking the running
 *            LCM, counting each time it changes
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 11, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd.h"

static bool A056836_is_prime_power(uint64_t x)
{
    if (x < 2) return true;
    uint64_t r = x;
    int distinct = 0;
    for (uint64_t p = 2; p * p <= r; ++p) {
        if (r % p == 0) {
            if (++distinct > 1) return false;
            while (r % p == 0) r /= p;
        }
    }
    if (r > 1) ++distinct;
    return distinct == 1;
}

seq_t a(idx_t n)
{
    seq_t l = 1;
    idx_t idx = 0;
    if (n == 0) return l;
    for (uint64_t m = 2; m < 200000; ++m) {
        if (A056836_is_prime_power(m)) continue;
        seq_t mm = (seq_t)m;
        seq_t g = gcd(l, mm);
        seq_t nl = l / g * mm;
        if (nl != l) {
            l = nl;
            ++idx;
            if (idx == n) return l;
        }
    }
    return l;
}
