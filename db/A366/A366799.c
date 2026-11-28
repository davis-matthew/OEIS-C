/*
 * A366799  Number of divisors d of n that are not of the form 4k+2, as
 *          permuted by the Doudna sequence.
 * https://oeis.org/A366799
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A320111(A005940(1+n)); computed directly from the prime
 *            exponents of the Doudna number: if e_k is the exponent of
 *            prime(k), a(n) = max(e_1,1) * Product_{k>=2} (e_k+1)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    unsigned e[72];
    for (int k = 0; k < 72; k++) e[k] = 0;
    idx_t m = n;
    int i = 1;
    while (m > 0) {
        if (m & 1) {
            e[i]++;
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    seq_t r = (e[1] > 0) ? (seq_t)e[1] : (seq_t)1;
    for (int k = 2; k < 72; k++) {
        if (e[k]) r *= (seq_t)(e[k] + 1);
    }
    return r;
}
