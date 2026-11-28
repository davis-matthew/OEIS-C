/*
 * A319020  Let b_i(k) = 1 for k <= i; for n > i, b_i(n) = b_i(t(n)) +
 *          b_i(n-t(n)) where t = A063882. a(n) = 3*b_2(n)-2*n if n is even,
 *          a(n) = 3*b_4(n)-n if n is odd.
 * https://oeis.org/A319020
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   b_i(k)=1 for k<=i; b_i(n)=b_i(t(n))+b_i(n-t(n)) for n>i,
 *            t=A063882 (t(n)=t(n-t(n-1))+t(n-t(n-4)), t(1..4)=1);
 *            a(n)=3*b_2(n)-2*n if n even, a(n)=3*b_4(n)-n if n odd
 * Range:     i8 n <= 5762, i16 n <= 9216, i32 n <= 9216, i64 n <= 9216,
 *            i128 n <= 9216, big any n
 * Validated: full, pass, 9216 terms through n = 9216 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A319020_t = NULL;
static uint64_t *A319020_b2 = NULL;
static uint64_t *A319020_b4 = NULL;
static uint64_t A319020_max = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > A319020_max) {
        uint64_t m = n < 16 ? 16 : (uint64_t)n;
        free(A319020_t); free(A319020_b2); free(A319020_b4);
        A319020_t  = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
        A319020_b2 = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
        A319020_b4 = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
        if (!A319020_t || !A319020_b2 || !A319020_b4) abort();
        A319020_t[0] = A319020_b2[0] = A319020_b4[0] = 0;
        for (uint64_t i = 1; i <= m; i++) {
            if (i <= 4) A319020_t[i] = 1;
            else A319020_t[i] = A319020_t[i - A319020_t[i - 1]]
                              + A319020_t[i - A319020_t[i - 4]];
            if (i <= 2) A319020_b2[i] = 1;
            else A319020_b2[i] = A319020_b2[A319020_t[i]]
                               + A319020_b2[i - A319020_t[i]];
            if (i <= 4) A319020_b4[i] = 1;
            else A319020_b4[i] = A319020_b4[A319020_t[i]]
                               + A319020_b4[i - A319020_t[i]];
        }
        A319020_max = m;
    }
    if ((n & 1) == 0)
        return (seq_t)3 * (seq_t)A319020_b2[n] - (seq_t)2 * (seq_t)n;
    return (seq_t)3 * (seq_t)A319020_b4[n] - (seq_t)n;
}
