/*
 * A014806  Expansion of Jacobi theta constant (theta_2/2)^20.
 * https://oeis.org/A014806
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [q^n] psi(q)^20, where psi(q) = Sum_{k>=0} q^(k*(k+1)/2)
 *            (since theta_2/2 = q^(1/8)*psi(q)); computed as 20 sparse
 *            multiplications by psi(q) using only additions, so all
 *            arithmetic is exact (mod 2^bits when it overflows)
 * Range:     u8 n <= 2, u16 n <= 6, u32 n <= 27, u64 n <= 344,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A014806_vals = 0;
static idx_t A014806_len = 0; /* number of valid coefficients */

static void A014806_build(idx_t len) {
    seq_t *c = mem_new(seq_t, (size_t)len);
    c[0] = 1; /* psi^0 */
    for (int r = 0; r < 20; r++) {
        /* in-place multiply by psi(q), descending index */
        for (idx_t m = len; m-- > 0;) {
            seq_t s = c[m];
            idx_t t = 1, k = 1;
            while (t <= m) {
                s += c[m - t];
                k++;
                t += k;
            }
            c[m] = s;
        }
    }
    if (A014806_vals) mem_free(A014806_vals);
    A014806_vals = c;
    A014806_len = len;
}

seq_t a(idx_t n) {
    if (n >= A014806_len) {
        idx_t len = A014806_len ? A014806_len : 64;
        while (len < n + 1) len *= 2;
        A014806_build(len);
    }
    return A014806_vals[n];
}
