/*
 * A177445  Partial sums of A120562.
 * https://oeis.org/A177445
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A120562(k), where A120562(0)=A120562(1)=1,
 *            A120562(2m)=A120562(m), A120562(2m+1)=A120562(m)+A120562(m-1)
 *            for m>=1
 * Range:     u8 n <= 58, u16 n <= 1976, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t sz = (size_t)n + 2;
    seq_t *f = mem_new(seq_t, sz);
    if (!f) exit(1);
    f[0] = 1;
    f[1] = 1;
    seq_t sum = 0;
    for (idx_t i = 0; i <= n; ++i) {
        if (i >= 2) {
            idx_t k = i >> 1;
            if ((i & 1) == 0) f[i] = f[k];
            else f[i] = f[k] + f[k - 1];
        }
        sum += f[i];
    }
    mem_free(f);
    return sum;
}
