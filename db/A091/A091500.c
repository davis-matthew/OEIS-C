/*
 * A091500  Convergent of rows in triangle A091499, in which A091499(n,k)
 *          equals the k-th term of the convolution of the two prior rows
 *          indexed by (n-k) and (k-1).
 * https://oeis.org/A091500
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} A091499(n-1,k)*a(n-1-k), a(0)=1;
 *            A091499(r,0)=A091499(r,r)=1,
 *            A091499(r,k)=Sum_{j=0..min(r-k,k-1)}
 *            A091499(r-k,j)*A091499(k-1,k-j-1)
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 25, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t **A091500_rows = NULL;
static size_t A091500_nrows = 0, A091500_rcap = 0;
static seq_t *A091500_vals = NULL;
static size_t A091500_nvals = 0, A091500_vcap = 0;

static void A091500_add_row(void)
{
    size_t r = A091500_nrows;
    if (r >= A091500_rcap) {
        size_t nc = A091500_rcap ? A091500_rcap * 2 : 64;
        A091500_rows = (seq_t **)realloc(A091500_rows, nc * sizeof(seq_t *));
        A091500_rcap = nc;
    }
    seq_t *row = mem_new(seq_t, r + 1);
    for (size_t k = 0; k <= r; ++k) {
        if (k == 0 || k == r) {
            row[k] = (seq_t)1;
        } else {
            size_t jm = r - k;
            if (jm > k - 1) jm = k - 1;
            seq_t s = (seq_t)0;
            for (size_t j = 0; j <= jm; ++j)
                s += A091500_rows[r - k][j] * A091500_rows[k - 1][k - j - 1];
            row[k] = s;
        }
    }
    A091500_rows[r] = row;
    A091500_nrows++;
}

static void A091500_add_val(void)
{
    size_t m = A091500_nvals;
    if (m >= A091500_vcap) {
        size_t nc = A091500_vcap ? A091500_vcap * 2 : 64;
        A091500_vals = mem_resize(seq_t, A091500_vals, nc);
        A091500_vcap = nc;
    }
    if (m == 0) {
        A091500_vals[0] = (seq_t)1;
    } else {
        while (A091500_nrows < m) A091500_add_row();
        seq_t s = (seq_t)0;
        for (size_t k = 0; k < m; ++k)
            s += A091500_rows[m - 1][k] * A091500_vals[m - 1 - k];
        A091500_vals[m] = s;
    }
    A091500_nvals++;
}

seq_t a(idx_t n)
{
    while (A091500_nvals <= (size_t)n) A091500_add_val();
    return A091500_vals[(size_t)n];
}
