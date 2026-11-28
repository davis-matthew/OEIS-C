/*
 * A118803  Self-convolution square-root of A118802, which is the row squared
 *          sums of triangle A118801.
 * https://oeis.org/A118803
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (B(n) - Sum_{i=1..n-1} a(i)*a(n-i))/2 with a(0) = 1,
 *            where B(n) = A118802(n) = Sum_{k=0..n} U(n,k)^2 and U(n,k) =
 *            |A118801(n,k)|: U(n,0) = 1, U(n,k) = U(n-1,k-1) + 2*U(n-1,k),
 *            U(n,n) = 1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 11, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *U  = mem_new(seq_t, n + 1);
    seq_t *av = mem_new(seq_t, n + 1);
    seq_t result;
    idx_t r, k, i;

    U[0] = 1;
    av[0] = 1;
    for (r = 1; r <= n; r++) {
        /* update the row in place, from high k down */
        for (k = r; k >= 1; k--) {
            U[k] = U[k - 1] + 2 * U[k];
        }
        seq_t s = 0;
        for (k = 0; k <= r; k++) {
            s += U[k] * U[k];
        }
        for (i = 1; i < r; i++) {
            s -= av[i] * av[r - i];
        }
        av[r] = s / 2;
    }
    result = av[n];
    mem_free(U);
    mem_free(av);
    return result;
}
