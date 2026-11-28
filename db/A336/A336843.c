/*
 * A336843  Period of binary representation of 1/A003961(n): a(n) =
 *          A007733(A003961(n)).
 * https://oeis.org/A336843
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007733(A003961(n)) = multiplicative order of 2 modulo
 *            A003961(n) (which is always odd)
 * Range:     u8 n <= 47, u16 n <= 1535, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static seq_t A336843_shift(idx_t n) {
    seq_t result = 1;
    uint64_t m = (uint64_t)n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)q;
            }
        }
    }
    if (m > 1) {
        result *= (seq_t)next_prime(m);
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t mod = A336843_shift(n);
    if (mod == 1) return (seq_t)1;
    seq_t power = (seq_t)2 % mod;
    seq_t order = 1;
    while (power != 1) {
        seq_t rest = mod - power;
        if (power >= rest) power = power - rest;
        else power = power + power;
        order++;
    }
    return order;
}
