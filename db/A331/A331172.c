/*
 * A331172  a(n) = min(n, A289234(n)), where A289234 is primorial base
 *          "reciprocal" flip.
 * https://oeis.org/A331172
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = min(n, A289234(n)); A289234 replaces each nonzero
 *            primorial-base digit d (base prime p) by its inverse mod p
 * Range:     u8 n <= 251, u16 n <= 30029, u32 n <= 30029, u64 n <= 30029,
 *            u128 n <= 30029, big any n
 * Validated: full, pass, 30030 terms through n = 30029 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A331172_next_prime(uint64_t p)
{
    uint64_t c = p + 1;
    for (;; ++c) {
        int ok = 1;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) return c;
    }
}

static uint64_t A331172_inv(uint64_t d, uint64_t p)
{
    for (uint64_t x = 1; x < p; ++x) {
        if ((x * d) % p == 1) return x;
    }
    return 0;
}

seq_t a(idx_t n)
{
    seq_t result = 0;
    seq_t mult = 1;
    idx_t rem = n;
    uint64_t p = 1;

    while (rem > 0) {
        p = A331172_next_prime(p);
        uint64_t digit = (uint64_t)(rem % p);
        rem = rem / p;
        if (digit != 0) {
            result += (seq_t)A331172_inv(digit, p) * mult;
        }
        mult *= (seq_t)p;
    }

    seq_t nn = (seq_t)n;
    return result < nn ? result : nn;
}
