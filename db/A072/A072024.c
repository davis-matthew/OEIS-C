/*
 * A072024  Table by antidiagonals of T(n,k) = ((n+1)^k - (-n)^k)/(2*n+1).
 * https://oeis.org/A072024
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   not stated
 * Range:     u8 n <= 46, u16 n <= 93, u32 n <= 194, u64 n <= 471,
 *            u128 n <= 1186, big any n
 * Validated: full, pass, 1276 terms through n = 1275 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* The sequence A072024:  a(n) is the entry in a table built on the
   formula                                              
        T(n,k) = ((n+1)^k - (-n)^k)/(2n+1)             
   where the tuple (n,k) is obtained by reading the table
   by antidiagonals (offset 0).  The recurrence
        T(n,0)=0 ,  T(n,1)=1 ,
        T(n,k)=T(n,k-1)+n(n+1)T(n,k-2)   (k≥2)
   is used so that no 64‑bit overflows occur when the result
   still fits in a 64‑bit word.  For arbitrary‑precision builds
   the same recurrence gives the exact result. */

#include <stdint.h>

/* compute T(row,k) using the above recurrence, with all
   intermediate arithmetic performed in 128‑bit so that
   64‑bit builds are safe whenever the final result fits in
   a 64‑bit word.  */
static seq_t T_row_k(idx_t row, idx_t col)
{
    if (col == 0) return 0;
    if (col == 1) return 1;

    /* in seq_t: the terms only grow, so a value that fits never passes
       through a larger one (the old 128-bit intermediates cut values past
       2^128 under big, a(1187)) */
    seq_t t0 = 0;                            /* T(row,0) */
    seq_t t1 = 1;                            /* T(row,1) */
    seq_t r_mul = (seq_t)row * (seq_t)(row + 1);

    for (idx_t i = 2; i <= col; ++i) {
        seq_t t2 = t1 + r_mul * t0;
        t0 = t1;
        t1 = t2;
    }
    return (seq_t)t1;
}

/* map the linear index n to the pair (row,col) obtained by
   reading the table by antidiagonals.  */
static void index_to_row_col(idx_t n, idx_t *row, idx_t *col)
{
    /* find d such that d(d+1)/2 <= n < (d+1)(d+2)/2 */
    idx_t d = 0;
    while ((unsigned __int128)(d + 1) * (d + 2) / 2 <= n)
        ++d;

    *row = n - d * (d + 1) / 2;
    *col = d - *row;
}

/* main sequence function */
seq_t a(idx_t n)
{
    idx_t row, col;
    index_to_row_col(n, &row, &col);
    return T_row_k(row, col);
}
