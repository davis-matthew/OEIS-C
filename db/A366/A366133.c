/*
 * A366133  Triangle read by rows: coefficients in expansion of another
 *          Asveld's polynomials Pi_j(x).
 * https://oeis.org/A366133
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = binomial(n,k)*A005444(n-k); a(n) is the row-major
 *            flattening of the triangle (row r has r+1 terms, k = 0..r)
 * Range:     i8 n <= 14, i16 n <= 35, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A005444_a(idx_t n) {
    seq_t *prev = mem_new(seq_t, (n + 1));
    seq_t *curr = mem_new(seq_t, (n + 1));

    prev[0] = 1;

    for (idx_t i = 1; i <= n; i++) {
        curr[0] = 0;
        for (idx_t j = 1; j <= i; j++) {
            curr[j] = prev[j-1] - (seq_t)(i - 1) * prev[j];
        }

        seq_t *temp = prev;
        prev = curr;
        curr = temp;
    }

    seq_t result = 0;
    seq_t fact = 1;
    seq_t fib_prev = 0, fib_curr = 1;
    for (idx_t k = 0; k <= n; k++) {
        result += fact * fib_curr * prev[k];

        if (k < n) {
            fact *= (seq_t)(k + 1);
            seq_t fib_next = fib_prev + fib_curr;
            fib_prev = fib_curr;
            fib_curr = fib_next;
        }
    }

    mem_free(prev);
    mem_free(curr);

    return result;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    /* binomial(r, k) computed multiplicatively */
    idx_t kk = (k < r - k) ? k : r - k;
    seq_t b = 1;
    for (idx_t i = 0; i < kk; i++) {
        b = b * (seq_t)(r - i) / (seq_t)(i + 1);
    }

    return b * A005444_a(r - k);
}
