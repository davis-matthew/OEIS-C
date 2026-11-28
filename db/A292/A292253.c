/*
 * A292253  a(1) = 0, a(2) = 1, and for n > 2, a(n) = 2*a(A252463(n)) + [n ==
 *          1 (mod 2)]*[J(3|n) == 1], where J is the Jacobi-symbol.
 * https://oeis.org/A292253
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, a(2) = 1, and for n > 2, a(n) = 2*a(A252463(n)) + [n
 *            == 1 (mod 2)]*[J(3|n) == 1]; computed iteratively, J(3|n)=1 iff
 *            n mod 12 is 1 or 11
 * Range:     u8 n <= 22, u16 n <= 58, u32 n <= 136, u64 n <= 312,
 *            u128 n <= 726, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t A292253_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (!is_prime((idx_t)p)) --p;
    return p;
}

static uint64_t A292253_step(uint64_t n)
{
    if (n == 1) return 1;
    if ((n & 1u) == 0) return n >> 1;
    uint64_t m = n, result = 1;
    uint64_t p = 3;
    while (p <= m / p) {
        if (m % p == 0) {
            uint64_t base = A292253_prev_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= base;
            }
        }
        p += 2;
    }
    if (m > 1) result *= A292253_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    seq_t r = 0;
    seq_t pw = 1;
    uint64_t x = (uint64_t)n;
    while (x > 2) {
        uint64_t m = x % 12;
        if (m == 1 || m == 11) r += pw;
        pw *= 2;
        x = A292253_step(x);
    }
    if (x == 2) r += pw;
    return r;
}
