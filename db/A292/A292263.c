/*
 * A292263  a(n) = A292264(A243071(n)).
 * https://oeis.org/A292263
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0, a(2) = 1, and for n > 2, a(n) = 2*a(A252463(n)) + [n
 *            == +-1 (mod 6)]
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

static uint64_t A292263_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    while (!is_prime((idx_t)p)) --p;
    return p;
}

static uint64_t A292263_step(uint64_t n)
{
    if (n == 1) return 1;
    if ((n & 1u) == 0) return n >> 1;
    uint64_t m = n, result = 1;
    uint64_t p = 3;
    while (p <= m / p) {
        if (m % p == 0) {
            uint64_t base = A292263_prev_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= base;
            }
        }
        p += 2;
    }
    if (m > 1) result *= A292263_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    seq_t r = 0;
    seq_t pw = 1;
    uint64_t x = (uint64_t)n;
    while (x > 2) {
        uint64_t m6 = x % 6;
        if (m6 == 1 || m6 == 5) r += pw;
        pw *= 2;
        x = A292263_step(x);
    }
    if (x == 2) r += pw;
    return r;
}
