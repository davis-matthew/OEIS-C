/*
 * A028109  Duplicate of A003468.
 * https://oeis.org/A028109
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   G.f. 1/((1-4x)(1-5x)(1-6x)(1-7x)); a(n) = A003468(n+3), i.e.
 *            c4(m)=4^m, c5(m)=5*c5(m-1)+c4(m), c6(m)=6*c6(m-1)+c5(m),
 *            c7(m)=7*c7(m-1)+c6(m), all 1 at m=0; a(n)=c7(n)
 * Range:     i8 n <= 1, i16 n <= 3, i32 n <= 8, i64 n <= 8, i128 n <= 8,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n) {
    seq_t c4 = 1, c5 = 1, c6 = 1, c7 = 1;
    idx_t m;
    for (m = 1; m <= n; m++) {
        c4 = c4 * 4;
        c5 = c5 * 5 + c4;
        c6 = c6 * 6 + c5;
        c7 = c7 * 7 + c6;
    }
    return c7;
}
