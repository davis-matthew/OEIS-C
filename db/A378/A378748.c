/*
 * A378748  Möbius transform of A378747.
 * https://oeis.org/A378748
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, a(n) = phi(n) + phi(A003961(n))/2 - n
 * Range:     u8 n <= 95, u16 n <= 3071, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

seq_t a(idx_t n) {
    if (n <= (idx_t)1) return (seq_t)1;
    uint64_t m = (uint64_t)n;
    seq_t ph = 1;
    seq_t phs = 1;
    bool halved = false;
    for (uint64_t p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            uint64_t f = q - 1;
            if (!halved) { f /= 2; halved = true; }
            ph *= (seq_t)(p - 1);
            phs *= (seq_t)f;
            m /= p;
            while (m % p == 0) {
                m /= p;
                ph *= (seq_t)p;
                phs *= (seq_t)q;
            }
        }
    }
    if (m > 1) {
        uint64_t q = next_prime(m);
        uint64_t f = q - 1;
        if (!halved) { f /= 2; halved = true; }
        ph *= (seq_t)(m - 1);
        phs *= (seq_t)f;
    }
    return ph + phs - (seq_t)n;
}
