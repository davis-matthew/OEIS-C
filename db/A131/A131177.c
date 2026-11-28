/*
 * A131177  Duplicate of A092498.
 * https://oeis.org/A131177
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A092498(n-1) = (4*m^3 + 21*m^2 + 35*m + 18 -
 *            6*floor((m+2)/3)) / 18, where m = n-1
 * Range:     i8 n <= 2, i16 n <= 18, i32 n <= 18, i64 n <= 18, i128 n <= 18,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 18 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A092498_a(idx_t n) {
    seq_t nseq = (seq_t)n;
    seq_t floor_div = (nseq + (seq_t)2) / (seq_t)3;
    seq_t num = (seq_t)4 * nseq * nseq * nseq
              + (seq_t)21 * nseq * nseq
              + (seq_t)35 * nseq
              + (seq_t)18
              - (seq_t)6 * floor_div;
    return num / (seq_t)18;
}

seq_t a(idx_t n) {
    return A092498_a(n - 1);
}
