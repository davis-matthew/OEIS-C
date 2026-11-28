/*
 * A275950  Square array A(1,k) = A265905(k), A(n>1,k) = A(n-1, k+1) - A(n-1,
 *          k); successive differences of A265905 read by descending
 *          antidiagonals as A(1,1), A(1,2), A(2,1), A(1,3), A(2,2), A(3,1),
 *          ...
 * https://oeis.org/A275950
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(1,k) = A265905(k), A(n,k) = A(n-1,k+1) - A(n-1,k); a(n) is A
 *            read by descending antidiagonals. A265905: b(1)=1,
 *            b(n)=b(n-1)+A153880(b(n-1))
 * Range:     u8 n <= 10, u16 n <= 28, u32 n <= 78, u64 n <= 210,
 *            u128 n <= 406, big any n
 * Validated: full, pass, 406 terms through n = 406 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* A153880(x): sum of d_k*(k+1)! over factorial-base digits d_k of x */
static seq_t A275950_f153880(seq_t x)
{
    seq_t r = x;
    seq_t sum = 0;
    seq_t fact = 1; /* k! */
    for (unsigned k = 1; r > 0 && k < 200; k++) {
        fact = fact * (seq_t)(k + 1); /* (k+1)! */
        seq_t d = r % (seq_t)(k + 1);
        r = r / (seq_t)(k + 1);
        sum += d * fact;
    }
    return sum;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    /* find antidiagonal d: d(d-1)/2 < n <= d(d+1)/2 */
    idx_t d = 1;
    while ((idx_t)(d * (d + 1) / 2) < n) d++;
    idx_t i = n - d * (d - 1) / 2;   /* row, 1..d */
    idx_t k = d + 1 - i;             /* column */

    size_t cnt = (size_t)d + 1;
    seq_t *t = mem_new(seq_t, cnt);
    t[1] = (seq_t)1;
    for (size_t j = 2; j <= (size_t)d; j++)
        t[j] = t[j - 1] + A275950_f153880(t[j - 1]);

    size_t lo = (size_t)k, hi = (size_t)d;
    for (idx_t r = 1; r < i; r++) {
        for (size_t j = lo; j < hi; j++)
            t[j] = t[j + 1] - t[j];
        hi--;
    }
    seq_t res = t[lo];
    mem_free(t);
    return res;
}
