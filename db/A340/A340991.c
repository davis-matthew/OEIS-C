/*
 * A340991  Triangle T(n,k) whose k-th column is the k-fold self-convolution
 *          of the primes; triangle T(n,k), n>=0, 0<=k<=n, read by rows.
 * https://oeis.org/A340991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,c) where r(r+1)/2 <= n < (r+1)(r+2)/2 and T(n,k) =
 *            [x^n]( Σ_{j≥1} prime(j)·x^j )^k. The triangle is built with the
 *            recurrence T(r,0) = 0 (r>0), T(0,0) = 1, T(r,k) = Σ_{j=1..r}
 *            prime(j)·T(r-j,k-1) (k>0)
 * Range:     u8 n <= 23, u16 n <= 70, u32 n <= 219, u64 n <= 759,
 *            u128 n <= 2739, big any n
 * Validated: full, pass, 20301 terms through n = 20300 (2026-11-20)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

/* ----------------------------------------------------------- */
/*  Pre‑compute a small list of primes.  The sieve limit is   */
/*  chosen to contain at least 200 primes (more than enough for */
/*  the required rows).                                         */
/* ----------------------------------------------------------- */
/* the first primes, extended as rows need them (row r uses the first r);
   a fixed 350 primes and 200 rows ran out at row 200, n = 20100 */
static uint32_t *prime_list = NULL;
static size_t   prime_cnt = 0;
static size_t   prime_cap = 0;

static void init_primes(size_t count)
{
    uint32_t c = prime_cnt ? prime_list[prime_cnt - 1] + 1 : 2;
    while (prime_cnt < count) {
        bool is_p = true;
        for (size_t i = 0; i < prime_cnt && (uint64_t)prime_list[i] * prime_list[i] <= c; ++i)
            if (c % prime_list[i] == 0) { is_p = false; break; }
        if (is_p) {
            if (prime_cnt == prime_cap) {
                prime_cap = prime_cap ? prime_cap * 2 : 64;
                prime_list = (uint32_t *)realloc(prime_list, prime_cap * sizeof(uint32_t));
                if (!prime_list) abort();
            }
            prime_list[prime_cnt++] = c;
        }
        ++c;
    }
}

/* ----------------------------------------------------------- */
/*  Triangle storage.  triangle[r][k] == T(r,k).  The maximum   */
/*  row needed for n ≤ 10 000 is < 150, so we allow up to 200. */
/* ----------------------------------------------------------- */
static seq_t **triangle = NULL;     /* pointers to allocated rows   */
static size_t triangle_rows_done = 0;

/* ----------------------------------------------------------- */
/*  Build rows up to ‘rows_needed’ (inclusive of row 0).      */
/* ----------------------------------------------------------- */
static void compute_triangle_up_to(size_t rows_needed)
{
    if (rows_needed <= triangle_rows_done) return;
    init_primes(rows_needed);
    triangle = (seq_t **)realloc(triangle, rows_needed * sizeof(seq_t *));
    if (!triangle) abort();

    for (size_t r = triangle_rows_done; r < rows_needed; ++r) {
        /* allocate the current row */
        seq_t *row = mem_new(seq_t, (r + 1));
        triangle[r] = row;

        for (size_t k = 0; k <= r; ++k) {
            if (r == 0 && k == 0) {
                row[0] = (seq_t)1;      /* T(0,0)=1 */
            } else if (k == 0) {
                row[0] = (seq_t)0;      /* T(r,0)=0 for r>0 */
            } else {
                seq_t sum = (seq_t)0;
                for (size_t j = 1; j <= r; ++j) {
                    /* Skip if the prime index exceeds what we have */
                    if (j > prime_cnt) break;
                    seq_t pj   = (seq_t)prime_list[j - 1];
                    size_t prev_row = r - j;
                    size_t prev_col = k - 1;
                    if (prev_col <= prev_row) {
                        seq_t prev = triangle[prev_row][prev_col];
                        sum += pj * prev;      /* multiply & add in seq_t */
                    }
                }
                row[k] = sum;
            }
        }
    }
    triangle_rows_done = rows_needed;
}

/* ----------------------------------------------------------- */
/*  Public function required by the build.                     */
/* ----------------------------------------------------------- */
seq_t a(idx_t n)
{
    /* Find r such that r(r+1)/2 <= n < (r+1)(r+2)/2. */
    size_t r = 0;
    while (((r + 1) * (r + 2) / 2) <= (size_t)n) ++r;

    size_t col = (size_t)n - r * (r + 1) / 2;

    /* Ensure the triangle is computed up to row r. */
    compute_triangle_up_to(r + 1);

    return triangle[r][col];
}
