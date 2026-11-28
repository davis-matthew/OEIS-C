/*
 * A112860  2 together with A053032.
 * https://oeis.org/A112860
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with A001176(p) = 1 (Fibonacci mod p has
 *            exactly one zero per period); found by search
 * Range:     u8 n <= 20, u16 n <= 1001, u32 n <= 1001, u64 n <= 1001,
 *            u128 n <= 1001, big any n
 * Validated: full, pass, 1001 terms through n = 1001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A112860_is_prime(uint64_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static bool A112860_one_zero(uint64_t p) {
    uint64_t f0 = 0, f1 = 1, zeros = 0;
    do {
        if (f0 == 0) {
            zeros++;
            if (zeros >= 2) return false;
        }
        uint64_t f2 = f0 + f1;
        if (f2 >= p) f2 -= p;
        f0 = f1;
        f1 = f2;
    } while (!(f0 == 0 && f1 == 1));
    return true;
}

seq_t a(idx_t n) {
    uint64_t count = 0, p = 1;
    while (count < (uint64_t)n) {
        p++;
        if (A112860_is_prime(p) && A112860_one_zero(p)) count++;
    }
    return (seq_t)p;
}
