/*
 * A122944  Triangle read by rows: Row n is the expansion of the
 *          characteristic polynomial of an n X n submatrix of A131218 (0 <=
 *          i,j < n).
 * https://oeis.org/A122944
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   a(n) = coefficient of x^k in det(A - x*I), where A is the r X r
 *            matrix [A131218(i,j)], 0<=i,j<r, and n = r(r+1)/2 + k + 1,
 *            0<=k<=r. Computed with the Faddeev-LeVerrier recurrence (exact
 *            integer division)
 * Range:     i8 n <= 45, i16 n <= 96, i32 n <= 96, i64 n <= 96, i128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A131218_entry(idx_t i, idx_t j)
{
    idx_t gi = i ^ (i >> 1);
    idx_t gj = j ^ (j >> 1);
    return (gi & gj) == 0;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 < n) r++;
    idx_t k = n - r * (r + 1) / 2 - 1;
    int R = (int)r;
    int kk = (int)k;

    seq_t *c = mem_new(seq_t, R + 1);
    c[R] = 1;
    if (R > 0) {
        int *A = (int *)malloc(sizeof(int) * R * R);
        seq_t *M = mem_new(seq_t, R * R);
        seq_t *AM = mem_new(seq_t, R * R);
        for (int i = 0; i < R; i++)
            for (int j = 0; j < R; j++)
                A[i * R + j] = A131218_entry((idx_t)i, (idx_t)j);
        for (int i = 0; i < R; i++) M[i * R + i] = 1;
        for (int s = 1; s <= R; s++) {
            seq_t tr = 0;
            for (int i = 0; i < R; i++) {
                for (int j = 0; j < R; j++) {
                    seq_t sum = 0;
                    for (int l = 0; l < R; l++)
                        if (A[i * R + l]) sum += M[l * R + j];
                    AM[i * R + j] = sum;
                }
                tr += AM[i * R + i];
            }
            seq_t cv = -tr / (seq_t)s;
            c[R - s] = cv;
            if (s < R) {
                for (int i = 0; i < R * R; i++) M[i] = AM[i];
                for (int i = 0; i < R; i++) M[i * R + i] += cv;
            }
        }
        free(A);
        mem_free(M);
        mem_free(AM);
    }
    seq_t res = c[kk];
    mem_free(c);
    if (R & 1) res = -res;
    return res;
}
