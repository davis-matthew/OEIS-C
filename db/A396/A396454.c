/*
 * A396454  Possible values of (A000695(k) XOR k) + 1, in ascending order.
 * https://oeis.org/A396454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + (A000695(k) XOR k), k = 2^m + (bits b_1..b_{m-1});
 *            for n>=2 it is the r-th smallest of an affine GF(2) space (r =
 *            n-1-2^(m-1), m = floor(log2(n-1))+1), found by Gaussian
 *            elimination; a(1) = 1
 * Range:     u8 n <= 8, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    idx_t t = n - 1;
    unsigned m = 0;
    while ((t >> m) > 1) m++;
    m++;
    idx_t r = t - ((idx_t)1 << (m - 1));
    seq_t *v = mem_new(seq_t, m + 1);
    for (unsigned j = 1; j < m; j++) {
        seq_t x = ((seq_t)1 << (2 * j)) ^ ((seq_t)1 << j);
        for (unsigned i = j - 1; i >= 1; i--) {
            if (((x >> (2 * i)) & 1) != 0) x ^= v[i];
        }
        v[j] = x;
    }
    seq_t base = ((seq_t)1 << (2 * m)) ^ ((seq_t)1 << m);
    for (unsigned i = m - 1; i >= 1; i--) {
        if (((base >> (2 * i)) & 1) != 0) base ^= v[i];
    }
    for (unsigned j = 1; j < m; j++) {
        if ((r >> (j - 1)) & 1) base ^= v[j];
    }
    mem_free(v);
    return base + 1;
}
