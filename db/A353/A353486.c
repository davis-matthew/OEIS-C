/*
 * A353486  Primorial base exp-function reduced modulo 4.
 * https://oeis.org/A353486
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A276086(n) mod 4; with primorial-base digits d_k of n,
 *            a(n) = 2 if n is odd, else (-1)^(sum of d_k over primes p_k == 3
 *            mod 4) mod 4
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A353486_next_prime(uint64_t p)
{
    for (uint64_t c = p + 1; ; ++c) {
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; ++d) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) return c;
    }
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m & 1ULL)
        return (seq_t)2;

    uint64_t p = 2;
    unsigned parity = 0;
    while (m > 0) {
        uint64_t d = m % p;
        m /= p;
        if ((p & 3ULL) == 3ULL)
            parity ^= (unsigned)(d & 1ULL);
        p = A353486_next_prime(p);
    }
    return (seq_t)(parity ? 3 : 1);
}
