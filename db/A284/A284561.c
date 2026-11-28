/*
 * A284561  a(n) = A001222(A284567(n)).
 * https://oeis.org/A284561
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Omega(A284567(n)) = sum over primes p<=n of e_p, where
 *            e_p = XOR_{m=1..n} v_p(m); a(0)=0
 * Range:     u8 n <= 2250, u16 n <= 4260, u32 n <= 4260, u64 n <= 4260,
 *            u128 n <= 4260, big any n
 * Validated: full, pass, 4261 terms through n = 4260 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    if (n < 2) return 0;
    unsigned int *ex = (unsigned int *)calloc((size_t)n + 2, sizeof(unsigned int));
    if (!ex) return 0;
    for (idx_t m = 2; m <= n; m++) {
        idx_t r = m;
        for (idx_t p = 2; p <= r / p; p++) {
            if (r % p == 0) {
                unsigned int e = 0;
                while (r % p == 0) { r /= p; e++; }
                ex[p] ^= e;
            }
        }
        if (r > 1) ex[r] ^= 1u;
    }
    seq_t res = 0;
    for (idx_t p = 2; p <= n; p++) {
        res += (seq_t)ex[p];
    }
    free(ex);
    return res;
}
