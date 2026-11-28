/*
 * A157223  Number of primitive inequivalent oblique sublattices of centered
 *          rectangular lattice of index n.
 * https://oeis.org/A157223
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, changed
 * Formula:   a(n) = (A001615(n) - A060594(n))/2
 * Range:     u8 n <= 119, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    seq_t psi = 1;
    seq_t roots = 1;
    idx_t t = n;
    for (idx_t p = 2; p * p <= t; p++) {
        if (t % p == 0) {
            idx_t e = 0;
            while (t % p == 0) { t /= p; e++; }
            seq_t c = (seq_t)p + 1;
            for (idx_t i = 1; i < e; i++) c *= (seq_t)p;
            psi *= c;
            if (p == 2) {
                if (e == 2) roots *= 2;
                else if (e > 2) roots *= 4;
            } else {
                roots *= 2;
            }
        }
    }
    if (t > 1) {
        psi *= (seq_t)t + 1;
        if (t != 2) roots *= 2;
    }
    return (psi - roots) / 2;
}
