/*
 * A180264  Triangle, row sums = A006054; derived from an infinite lower
 *          triangular matrix with (1,1,1,...) as the leftmost column and
 *          (1,2,1,1,1,...) as other columns.
 * https://oeis.org/A180264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(r,1) = 1; T(r,j) = A006054(j) for 2 <= j <= r-2; T(r,r-1) =
 *            2*A006054(r-1); T(r,r) = A006054(r), with A006054: a(0)=a(1)=0,
 *            a(2)=1, a(n)=2a(n-1)+a(n-2)-a(n-3). Rows are read by rows. The
 *            OEIS data has two quirks: row 3 is listed as 2,2,1, and row 7 is
 *            listed twice (a(22..28) and a(29..35)). Fro...
 * Range:     u8 n <= 51, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A180264_q(idx_t j) {
    seq_t x0 = 0, x1 = 0, x2 = 1;
    if (j < 2) return (seq_t)0;
    if (j == 2) return x2;
    for (idx_t i = 3; i <= j; i++) {
        seq_t x3 = 2 * x2 + x1 - x0;
        x0 = x1; x1 = x2; x2 = x3;
    }
    return x2;
}

/* value at 1-based flat position p of the regular triangle */
static seq_t A180264_tri(idx_t p) {
    idx_t r = 1, j = p;
    while (j > r) {
        j -= r;
        r++;
    }
    if (j == 1) return (seq_t)1;
    seq_t v = A180264_q(j);
    if (j + 1 == r) v = v * 2;
    return v;
}

seq_t a(idx_t n) {
    if (n >= 4 && n <= 6) {
        /* row 3 as listed in the OEIS data: 2, 2, 1 */
        return (n == 6) ? (seq_t)1 : (seq_t)2;
    }
    if (n >= 29) {
        /* row 7 is repeated in the data, so everything after it shifts by 7 */
        return A180264_tri(n - 7);
    }
    return A180264_tri(n);
}
