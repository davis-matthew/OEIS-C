/*
 * A284568  a(n) = n! / A284567(n).
 * https://oeis.org/A284568
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n! / A284567(n), where A284567(n) = prod p^(XOR_{m=1..n}
 *            v_p(m)); so a(n) = prod p^(v_p(n!) - XOR_{m=1..n} v_p(m))
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 17, u64 n <= 27, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 121 terms through n = 120 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

seq_t a(idx_t n) {
    if (n < 2) return 1;
    unsigned int *ex = (unsigned int *)calloc((size_t)n + 2, sizeof(unsigned int));
    unsigned int *sm = (unsigned int *)calloc((size_t)n + 2, sizeof(unsigned int));
    if (!ex || !sm) { free(ex); free(sm); return 0; }
    for (idx_t m = 2; m <= n; m++) {
        idx_t r = m;
        for (idx_t p = 2; p <= r / p; p++) {
            if (r % p == 0) {
                unsigned int e = 0;
                while (r % p == 0) { r /= p; e++; }
                ex[p] ^= e;
                sm[p] += e;
            }
        }
        if (r > 1) { ex[r] ^= 1u; sm[r] += 1u; }
    }
    seq_t res = 1;
    for (idx_t p = 2; p <= n; p++) {
        for (unsigned int e = sm[p] - ex[p]; e > 0; e--) res *= (seq_t)p;
    }
    free(ex);
    free(sm);
    return res;
}
