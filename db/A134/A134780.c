/*
 * A134780  The square root of A134779.
 * https://oeis.org/A134780
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = b(n), where Sum_{k>=0} b(k)*x^k = A(x)^(1/2) and A(x) is
 *            the g.f. of A134779. * Recurrence: b(0) = 1, A134779(0) = 1; for
 *            n >= 1, * S(n) = Sum_{i=1..n-1} b(i)*b(n-i), * A134779(n) =
 *            least integer >= A134779(n-1)+2 with the same parity as S(n), *
 *            b(n) = (A134779(n) - S(n))/2
 * Range:     i8 n <= 11, i16 n <= 18, i32 n <= 32, i64 n <= 36, i128 n <= 36,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 36 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A134780_b = NULL;
static seq_t *A134780_A = NULL;
static size_t A134780_cap = 0;
static size_t A134780_done = 0;

seq_t a(idx_t n)
{
    if (A134780_cap == 0) {
        A134780_cap = 16;
        A134780_b = mem_new(seq_t, A134780_cap);
        A134780_A = mem_new(seq_t, A134780_cap);
        A134780_b[0] = 1;
        A134780_A[0] = 1;
        A134780_done = 0;
    }
    if ((size_t)n >= A134780_cap) {
        size_t nc = A134780_cap * 2;
        if (nc <= (size_t)n) nc = (size_t)n + 1;
        A134780_b = mem_resize(seq_t, A134780_b, nc);
        A134780_A = mem_resize(seq_t, A134780_A, nc);
        A134780_cap = nc;
    }
    for (size_t k = A134780_done + 1; k <= (size_t)n; ++k) {
        seq_t S = 0;
        for (size_t i = 1; i < k; ++i)
            S += A134780_b[i] * A134780_b[k - i];
        seq_t base = A134780_A[k - 1] + 2;
        bool sodd = (S % 2) != 0;
        bool bodd = (base % 2) != 0;
        if (sodd != bodd) base += 1;
        A134780_A[k] = base;
        A134780_b[k] = (base - S) / 2;
        A134780_done = k;
    }
    return A134780_b[(size_t)n];
}
