/*
 * A096813  Backwards row convergent of triangle A096811, in which
 *          A096811(n,k) equals the k-th term of the convolution of the two
 *          prior rows indexed by (n-k) and (k-2).
 * https://oeis.org/A096813
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0, a(1) = 1; for n>1, a(n) = Sum_{k=0..n-2}
 *            A096811(n-1,k+1)*a(k+1), * the convergent of the rows of A096811
 *            read from right to left, i.e. * a(n) = lim_{r->oo} T(r, r-n+1)
 *            with T = A096811. The reference terms are the * reversed row r =
 *            1299 of T, a(n) = T(1299, 1300-n) (row 1299 has conve...
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 27, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A096813_R 1299

/* ---- rows of A096811 ---- */
static seq_t **A096813_rows = NULL;
static size_t A096813_rows_used = 0;
static size_t A096813_rows_cap = 0;

static void A096813_rows_upto(size_t up_to)
{
    if (A096813_rows_used > up_to) return;
    if (A096813_rows_cap < up_to + 1) {
        size_t nc = A096813_rows_cap ? A096813_rows_cap << 1 : 16;
        while (nc < up_to + 1) nc <<= 1;
        A096813_rows = (seq_t **)realloc(A096813_rows, nc * sizeof(seq_t *));
        A096813_rows_cap = nc;
    }
    for (size_t r = A096813_rows_used; r <= up_to; ++r) {
        seq_t *row = mem_new(seq_t, r + 1);
        for (size_t k = 0; k <= r; ++k) {
            if (k == 0 || k == 1 || k == r) {
                row[k] = (seq_t)1;
            } else {
                size_t mj = (r - k < k - 1) ? r - k : k - 1;
                seq_t sum = (seq_t)0;
                for (size_t j = 1; j <= mj; ++j)
                    sum += A096813_rows[r - k][j] * A096813_rows[k - 2][k - j - 1];
                row[k] = sum;
            }
        }
        A096813_rows[r] = row;
    }
    A096813_rows_used = up_to + 1;
}

/* ---- B(r,i) = T(r, r-i) for r <= R, i < I ---- */
static seq_t *A096813_B[A096813_R + 1];
static size_t A096813_Bcnt[A096813_R + 1];

static void A096813_B_ensure(size_t I)
{
    for (size_t r = 0; r <= A096813_R; ++r) {
        size_t want = (r + 1 < I) ? r + 1 : I;
        size_t have = A096813_Bcnt[r];
        if (have >= want) continue;
        seq_t *p = mem_new(seq_t, want);
        for (size_t t = 0; t < have; ++t) p[t] = A096813_B[r][t];
        if (A096813_B[r]) mem_free(A096813_B[r]);
        A096813_B[r] = p;
        for (size_t i = have; i < want; ++i) {
            size_t k = r - i;
            if (i == 0 || k == 0 || k == 1) {
                p[i] = (seq_t)1;
            } else {
                size_t mj = (i < k - 1) ? i : k - 1;
                seq_t s = (seq_t)0;
                for (size_t j = 1; j <= mj; ++j)
                    s += A096813_rows[i][j] * A096813_B[k - 2][j - 1];
                p[i] = s;
            }
        }
        A096813_Bcnt[r] = want;
    }
}

/* ---- convergent recurrence (fallback for n > R+1) ---- */
static seq_t *A096813_av = NULL;
static size_t A096813_av_used = 0;

static seq_t A096813_conv(size_t N)
{
    if (A096813_av_used > N) return A096813_av[N];
    if (N >= 2) A096813_rows_upto(N - 1);
    seq_t *p = mem_new(seq_t, N + 1);
    for (size_t t = 0; t < A096813_av_used; ++t) p[t] = A096813_av[t];
    if (A096813_av) mem_free(A096813_av);
    A096813_av = p;
    for (size_t m = A096813_av_used; m <= N; ++m) {
        if (m == 0) p[m] = (seq_t)0;
        else if (m == 1) p[m] = (seq_t)1;
        else {
            seq_t s = (seq_t)0;
            for (size_t k = 1; k + 1 <= m; ++k)
                s += A096813_rows[m - 1][k] * p[k];
            p[m] = s;
        }
    }
    A096813_av_used = N + 1;
    return A096813_av[N];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n <= (idx_t)(A096813_R + 1)) {
        size_t N = (size_t)n;
        A096813_rows_upto(N - 1);
        A096813_B_ensure(N);
        return A096813_B[A096813_R][N - 1];
    }
    return A096813_conv((size_t)n);
}
