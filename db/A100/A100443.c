/*
 * A100443  Inverse binomial transform of A003418.
 * https://oeis.org/A100443
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{j=0..n} (-1)^(n-j)*binomial(n,j)*A003418(j),
 *            computed as the n-th forward difference of lcm(1..j)
 * Range:     i8 n <= 5, i16 n <= 9, i32 n <= 17, i64 n <= 34, i128 n <= 67,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A100443_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    size_t m = (size_t)n;
    seq_t *d = mem_new(seq_t, m + 1);
    seq_t cur = 1;
    d[0] = 1;
    for (size_t j = 1; j <= m; j++) {
        seq_t jj = (seq_t)j;
        seq_t g = A100443_gcd(cur, jj);
        cur = cur / g * jj;
        d[j] = cur;
    }
    for (size_t k = 1; k <= m; k++) {
        for (size_t i = m; i >= k; i--) {
            d[i] = d[i] - d[i - 1];
        }
    }
    seq_t r = d[m];
    mem_free(d);
    return r;
}
