/*
 * A214298  Number of n-th order connected Feynman diagrams.
 * https://oeis.org/A214298
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2^n*n!*A000698(n+1), where A000698(0)=1 and A000698(m) =
 *            (2m-1)!! - Sum_{k=1..m-1} (2k-1)!! * A000698(m-k)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 9, u128 n <= 16,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A000698_val(idx_t m) {
    seq_t *df = mem_new(seq_t, (size_t)m + 1);
    seq_t *b = mem_new(seq_t, (size_t)m + 1);
    df[0] = 1;
    b[0] = 1;
    for (idx_t i = 1; i <= m; i++) {
        df[i] = df[i - 1] * (seq_t)(2 * i - 1);
    }
    for (idx_t i = 1; i <= m; i++) {
        seq_t r = df[i];
        for (idx_t k = 1; k < i; k++) {
            r -= df[k] * b[i - k];
        }
        b[i] = r;
    }
    seq_t res = b[m];
    mem_free(df);
    mem_free(b);
    return res;
}

seq_t a(idx_t n) {
    seq_t f = 1;
    for (idx_t i = 1; i <= n; i++) {
        f *= (seq_t)2 * (seq_t)i;
    }
    return f * A000698_val(n + 1);
}
