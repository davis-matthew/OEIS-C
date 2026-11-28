/*
 * A142156  Triangle T(n,k)= n! if k=0, T(n,k) = -(n-k)!*A003319(k) if k > 0.
 * https://oeis.org/A142156
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,0) = n!, T(n,k) = -(n-k)!*A003319(k) for k>0; triangle read
 *            by rows, a(m) = T(n,k) with m = n(n+1)/2 + k
 * Range:     i8 n <= 20, i16 n <= 35, i32 n <= 49, i64 n <= 49, i128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t m)
{
    idx_t n = 0, k = m;
    while (k > n) {
        k -= n + 1;
        n++;
    }
    /* (n-k)! */
    seq_t f = 1;
    for (idx_t i = 2; i <= n - k; i++) f *= (seq_t)i;
    if (k == 0) return f;

    /* A003319(k) via a(i) = i! - sum_{j=1..i-1} j!*a(i-j) */
    seq_t *fact = mem_new(seq_t, (size_t)k + 1);
    seq_t *conn = mem_new(seq_t, (size_t)k + 1);
    fact[0] = 1;
    conn[0] = 1;
    for (idx_t i = 1; i <= k; i++) {
        fact[i] = fact[i - 1] * (seq_t)i;
        seq_t r = fact[i];
        for (idx_t j = 1; j < i; j++) r -= fact[j] * conn[i - j];
        conn[i] = r;
    }
    seq_t c = conn[k];
    mem_free(fact);
    mem_free(conn);
    return -(f * c);
}
