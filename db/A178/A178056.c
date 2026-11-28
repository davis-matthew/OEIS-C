/*
 * A178056  Integers equal to ((sqrt(A177926(k)/400)/4)/600)/36 for some k.
 * https://oeis.org/A178056
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (prime(n+6)-1)!/1728000 (equivalently
 *            A177771(n+6)/1728000, with A177771(k) = (prime(k)-1)!)
 * Range:     u8 none, u16 none, u32 none, u64 n <= 3, u128 n <= 6, big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a178056_isp(uint64_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    uint64_t target = (uint64_t)n + 6;
    uint64_t cnt = 0, p = 1;
    while (cnt < target) {
        ++p;
        if (a178056_isp(p)) ++cnt;
    }
    uint64_t m = p - 1;
    seq_t f = (seq_t)1;
    for (uint64_t i = 2; i <= m; ++i) {
        f *= (seq_t)i;
        if (i == 15) f /= (seq_t)1728000;
    }
    return f;
}
