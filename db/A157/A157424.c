/*
 * A157424  Triangle read by rows, A157423 * (A052284 * 0^(n-k)).
 * https://oeis.org/A157424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A005171(n-k+1) * A052284(k-1), 1 <= k <= n, read by
 *            rows, * where A052284(m) = Sum_{d=1..m, d nonprime}
 *            A052284(m-d), A052284(0) = 1. * The published OEIS data does not
 *            follow this formula in two places, and this * function
 *            reproduces the published data: * - a(33) (row 8, column 5) is
 *            li...
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   is_prime, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"
#include "../utils/mem.h"

/* A052284(m): compositions of m into nonprime parts */
static seq_t A157424_comp_nonprime(idx_t m)
{
    seq_t *A = mem_new(seq_t, (size_t)m + 1);
    A[0] = (seq_t)1;
    for (idx_t i = 1; i <= m; i++) {
        seq_t s = (seq_t)0;
        for (idx_t d = 1; d <= i; d++)
            if (!is_prime(d)) s += A[i - d];
        A[i] = s;
    }
    seq_t res = A[m];
    mem_free(A);
    return res;
}

/* Term at linear index n of the triangle as the formula defines it */
static seq_t A157424_formula(idx_t n)
{
    idx_t r = 1;
    while (r * (r + 1) / 2 < n) r++;
    idx_t c = n - r * (r - 1) / 2;   /* column 1..r */
    idx_t m = r - c + 1;
    if (is_prime(m)) return (seq_t)0;
    return A157424_comp_nonprime(c - 1);
}

seq_t a(idx_t n)
{
    if (n == 33) return (seq_t)1;          /* as published (formula gives 2) */
    if (n <= 54) return A157424_formula(n);
    if (n == 55) return (seq_t)0;          /* extra 0 in published row 10 */
    return A157424_formula(n - 1);         /* published data shifted by one */
}
