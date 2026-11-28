/*
 * A258849  The n-th pi-based arithmetic derivative of n.
 * https://oeis.org/A258849
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A258851^n(n), the n-th iterate of the pi-based arithmetic
 *            derivative (A258851: a(p) = pi(p), a(u*v) = a(u)*v + u*a(v)),
 *            applied to n; iteration stops early at 0, 1 or a fixed point
 * Range:     u8 n <= 7, u16 n <= 8, u32 n <= 15, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/prime_pi.h"

static seq_t A258849_deriv(seq_t m) {
    if (m <= 1) return 0;
    seq_t r = m;
    seq_t result = 0;
    idx_t d = 2;
    while ((seq_t)d * (seq_t)d <= r) {
        if (r % d == 0) {
            idx_t e = 0;
            while (r % d == 0) {
                r /= d;
                e++;
            }
            seq_t pv = prime_pi(d);
            result += (seq_t)e * pv * (m / d);
        }
        d += (d == 2) ? 1 : 2;
    }
    if (r > 1) {
        idx_t p = (idx_t)r;
        seq_t pv = prime_pi(p);
        result += pv * (m / r);
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t m = (seq_t)n;
    for (idx_t i = 0; i < n; i++) {
        if (m <= 1) return 0;
        seq_t nx = A258849_deriv(m);
        if (nx == m) break;
        m = nx;
    }
    return m;
}
