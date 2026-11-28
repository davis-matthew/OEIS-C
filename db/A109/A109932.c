/*
 * A109932  a(n) = f^n(n) = f applied n times to n, where f(n) = A007425(n).
 * https://oeis.org/A109932
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = f^n(n), f(m) = A007425(m) = Product_i T(e_i+1),
 *            T(k)=k(k+1)/2, m = Product p_i^e_i; iterated n times (stops
 *            early on fixed point / 2-cycle)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A109932_f(uint64_t n) {
    if (n <= 1) return 1;
    uint64_t result = 1;
    uint64_t temp = n;
    for (uint64_t p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            uint64_t e = 0;
            while (temp % p == 0) {
                e++;
                temp /= p;
            }
            uint64_t k = e + 1;
            result *= k * (k + 1) / 2;
        }
    }
    if (temp > 1) result *= 3;
    return result;
}

seq_t a(idx_t n) {
    uint64_t x = (uint64_t)n;
    uint64_t steps = (uint64_t)n;
    while (steps > 0) {
        uint64_t y = A109932_f(x);
        if (y == x) break;
        steps--;
        if (steps == 0) { x = y; break; }
        uint64_t z = A109932_f(y);
        if (z == x) {
            /* 2-cycle x <-> y; steps remaining after reaching y */
            x = (steps % 2 == 1) ? x : y;
            /* steps remaining counts from y: odd -> x, even -> y */
            break;
        }
        x = y;
    }
    return (seq_t)x;
}
