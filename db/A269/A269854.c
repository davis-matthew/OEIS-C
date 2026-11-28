/*
 * A269854  Permutation of natural numbers: a(1) = 1, a(2n) = 2*a(n), a(2n+1)
 *          = 2+A003961(a(n)).
 * https://oeis.org/A269854
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(1) = 1, a(2n) = 2*a(n), a(2n+1) = 2 + A003961(a(n))
 * Range:     u8 n <= 92, u16 n <= 2080, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static seq_t A003961_shift(seq_t m) {
    seq_t result = 1;
    seq_t p = 2;
    while (p * p <= m) {
        if (m % p == 0) {
            seq_t q = (seq_t)next_prime((uint64_t)p);
            while (m % p == 0) {
                m /= p;
                result *= q;
            }
        }
        p += (p == 2) ? 1 : 2;
    }
    if (m > 1) {
        result *= (seq_t)next_prime((uint64_t)m);
    }
    return result;
}

seq_t a(idx_t n) {
    int top = 63;
    while (top > 0 && !((n >> top) & 1)) top--;
    seq_t v = 1;
    for (int i = top - 1; i >= 0; i--) {
        if ((n >> i) & 1) {
            v = A003961_shift(v) + 2;
        } else {
            v = v * 2;
        }
    }
    return v;
}
