/*
 * A163267  Partial sums of A118977.
 * https://oeis.org/A163267
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} b(k), where b = A118977: b(0)=0, b(1)=1,
 *            b(2^i+j) = b(j)+b(j+1) for 0 <= j < 2^i
 * Range:     u8 n <= 54, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    seq_t *b = mem_new(seq_t, (size_t)n + 2);
    seq_t sum = 0;
    idx_t p = 1;
    for (idx_t k = 0; k <= n; k++) {
        if (k == 0) {
            b[0] = 0;
        } else if (k == 1) {
            b[1] = 1;
        } else {
            while ((p << 1) <= k) p <<= 1;
            idx_t j = k - p;
            b[k] = b[j] + b[j + 1];
        }
        sum += b[k];
    }
    mem_free(b);
    return sum;
}
