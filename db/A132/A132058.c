/*
 * A132058  Row sums of triangle A132057 (s2(8)).
 * https://oeis.org/A132058
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=1..n} T(n,m), T(n,m) = 7*(7*(n-1)+m)*T(n-1,m)/n +
 *            m*T(n-1,m-1)/n, T(1,1)=1, T(n,0)=0
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 12, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A132058_row = NULL;   /* current triangle row, indices 0..done */
static seq_t *A132058_sums = NULL;  /* row sums, indices 1..done */
static idx_t A132058_done = 0;
static idx_t A132058_cap = 0;

seq_t a(idx_t n)
{
    if (n < 1)
        return 0;
    if (n > A132058_done) {
        if (n + 2 > A132058_cap) {
            idx_t cap = n + 2;
            A132058_row = mem_resize(seq_t, A132058_row, cap);
            A132058_sums = mem_resize(seq_t, A132058_sums, cap);
            A132058_cap = cap;
        }
        if (A132058_done == 0) {
            A132058_row[0] = 0;
            A132058_row[1] = 1;
            A132058_sums[1] = 1;
            A132058_done = 1;
        }
        for (idx_t r = A132058_done + 1; r <= n; ++r) {
            seq_t sum = 0;
            A132058_row[r] = 0;
            for (idx_t m = r; m >= 1; --m) {
                seq_t numer = (seq_t)7 * ((seq_t)7 * (seq_t)(r - 1) + (seq_t)m) * A132058_row[m]
                              + (seq_t)m * A132058_row[m - 1];
                A132058_row[m] = numer / (seq_t)r;
                sum += A132058_row[m];
            }
            A132058_row[0] = 0;
            A132058_sums[r] = sum;
            A132058_done = r;
        }
    }
    return A132058_sums[n];
}
