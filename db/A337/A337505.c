/*
 * A337505  Number of sequences of length 2*n covering an initial interval of
 *          positive integers and splitting into n maximal anti-runs.
 * https://oeis.org/A337505
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005649(n)*binomial(2*n-1,n), a(0)=1; A005649(n) =
 *            Sum_{k=0..n} (k+1)*k!*S2(n,k)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 7, u64 n <= 12, u128 n <= 22,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A005649_a(idx_t n) {
    seq_t *row = mem_new(seq_t, (size_t)n + 2);
    row[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        for (idx_t k = m; k >= 1; k--) {
            row[k] = (seq_t)k * (row[k - 1] + row[k]);
        }
        row[0] = 0;
    }
    seq_t s = 0;
    for (idx_t k = 0; k <= n; k++) {
        s += ((seq_t)k + 1) * row[k];
    }
    mem_free(row);
    return s;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t c = 1;
    for (idx_t i = 1; i <= n; i++) {
        c = c * ((seq_t)n - 1 + (seq_t)i) / (seq_t)i;
    }
    return A005649_a(n) * c;
}
