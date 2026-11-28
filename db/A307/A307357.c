/*
 * A307357  Row sums of triangle A307116.
 * https://oeis.org/A307357
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A307116(n,k); the triangle row is built
 *            directly, storing each entry as a Fibonacci index (F(i)+F(j) is
 *            a Fibonacci number only when |i-j| = 1, or when i = j = 2)
 * Range:     u8 n <= 95, u16 n <= 11856, u32 n <= 11954, u64 n <= 12116,
 *            u128 n <= 11929, big n <= 11749
 * Validated: full, timeout, 11750 terms through n = 11749 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    /* row[j] = k means the entry is F(k), with k >= 2 (F(2) = 1, F(3) = 2, ...) */
    unsigned int *row = (unsigned int *)malloc(((size_t)n + 2) * sizeof(unsigned int));
    if (!row) return (seq_t)0;
    row[0] = 2;
    for (idx_t r = 1; r <= n; ++r) {
        row[r] = 2;
        for (idx_t j = r - 1; j >= 1; --j) {
            unsigned int x = row[j - 1], y = row[j];
            unsigned int nk;
            if (x == y) {
                nk = (x == 2) ? 3u : 2u;           /* 1+1 = 2 = F(3); otherwise 2F(k) is not Fibonacci */
            } else if (x + 1 == y || y + 1 == x) {
                nk = (x > y ? x : y) + 1;          /* F(k) + F(k-1) = F(k+1) */
            } else {
                nk = 2;                             /* the sum is not a Fibonacci number: write 1 */
            }
            row[j] = nk;
        }
    }

    unsigned int maxk = 2;
    for (idx_t k = 0; k <= n; ++k) if (row[k] > maxk) maxk = row[k];

    seq_t *fib = mem_new(seq_t, (size_t)maxk + 1);
    fib[0] = (seq_t)0;
    fib[1] = (seq_t)1;
    for (unsigned int i = 2; i <= maxk; ++i) fib[i] = fib[i - 1] + fib[i - 2];

    seq_t sum = (seq_t)0;
    for (idx_t k = 0; k <= n; ++k) sum += fib[row[k]];

    mem_free(fib);
    free(row);
    return sum;
}
