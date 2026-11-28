/*
 * A022605  Expansion of Product_{m>=1} (1+q^m)^(-10).
 * https://oeis.org/A022605
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   Product_{m>=1} (1+q^m)^(-10) = Product_{m odd} (1-q^m)^10
 *            (Euler), so a(n) = [q^n] Product_{m odd, m<=n} Sum_{j=0..10}
 *            (-1)^j*C(10,j)*q^(m*j); a(0) = 1. Uses only + - * (no division),
 *            so wrapped intermediates still give exact terms whenever the
 *            term fits in seq_t
 * Range:     i8 n <= 2, i16 n <= 10, i32 n <= 38, i64 n <= 142, i128 n <= 533,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A022605_cache = 0;
static idx_t A022605_count = 0;

seq_t a(idx_t n) {
    static const int C10[11] = {1, 10, 45, 120, 210, 252, 210, 120, 45, 10, 1};
    if (n < A022605_count) return A022605_cache[n];
    idx_t N = n;
    if (N < 2 * A022605_count) N = 2 * A022605_count;
    if (N < 64) N = 64;
    seq_t *r = mem_new(seq_t, N + 1);
    r[0] = 1;
    for (idx_t m = 1; m <= N; m += 2) {
        /* multiply r by (1 - q^m)^10, in place, descending index */
        for (idx_t i = N; ; i--) {
            seq_t acc = 0;
            idx_t off = m;
            for (int j = 1; j <= 10 && off <= i; j++, off += m) {
                if (j & 1) acc -= r[i - off] * (seq_t)C10[j];
                else       acc += r[i - off] * (seq_t)C10[j];
            }
            r[i] += acc;
            if (i == m) break;
        }
    }
    if (A022605_cache) mem_free(A022605_cache);
    A022605_cache = r;
    A022605_count = N + 1;
    return A022605_cache[n];
}
