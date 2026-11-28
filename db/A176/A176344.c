/*
 * A176344  T(n,k) = 1 + A176343(n) - A176343(k) - A176343(n-k), triangle read
 *          by rows (n >= 0, 0 <= k <= n).
 * https://oeis.org/A176344
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(n,k) = 1 + A176343(n) - A176343(k) - A176343(n-k), triangle
 *            read by rows; A176343(m) = Fibonacci(m)*A176343(m-1) + 1,
 *            A176343(0) = 0
 * Range:     u8 n <= 21, u16 n <= 36, u32 n <= 66, u64 n <= 120,
 *            u128 n <= 231, big any n
 * Validated: full, pass, 2926 terms through n = 2925 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;

    seq_t *A = mem_new(seq_t, (size_t)r + 1);
    if (!A) return 0;
    seq_t f1 = 1, f2 = 1; /* F(i-1), F(i) at i=1 */
    A[0] = 0;
    for (idx_t i = 1; i <= r; ++i) {
        seq_t fi;
        if (i <= 2) fi = 1;
        else {
            seq_t f3 = f1 + f2;
            f1 = f2;
            f2 = f3;
            fi = f2;
        }
        A[i] = fi * A[i - 1] + 1;
    }
    seq_t res = (seq_t)1 + A[r];
    res = res - A[k];
    res = res - A[r - k];
    mem_free(A);
    return res;
}
