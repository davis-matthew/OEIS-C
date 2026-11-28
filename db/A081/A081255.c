/*
 * A081255  Duplicate of A005371.
 * https://oeis.org/A081255
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = L(L(n)), where L(k) = Lucas numbers, L(0)=2, L(1)=1,
 *            L(k)=L(k-1)+L(k-2) (duplicate of A005371)
 * Range:     i8 n <= 4, i16 n <= 6, i32 n <= 7, i64 n <= 9, i128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static void A005371_matrix_mult(seq_t a[2][2], seq_t b[2][2], seq_t result[2][2]) {
    seq_t temp[2][2];
    temp[0][0] = a[0][0] * b[0][0] + a[0][1] * b[1][0];
    temp[0][1] = a[0][0] * b[0][1] + a[0][1] * b[1][1];
    temp[1][0] = a[1][0] * b[0][0] + a[1][1] * b[1][0];
    temp[1][1] = a[1][0] * b[0][1] + a[1][1] * b[1][1];
    result[0][0] = temp[0][0];
    result[0][1] = temp[0][1];
    result[1][0] = temp[1][0];
    result[1][1] = temp[1][1];
}

static seq_t A005371_lucas(seq_t n) {
    if (n == 0) return (seq_t)2;
    if (n == 1) return (seq_t)1;

    seq_t M[2][2] = {{(seq_t)1, (seq_t)1}, {(seq_t)1, (seq_t)0}};
    seq_t result[2][2] = {{(seq_t)1, (seq_t)0}, {(seq_t)0, (seq_t)1}};

    while (n > 0) {
        if (n % 2 == 1) {
            seq_t temp[2][2];
            A005371_matrix_mult(result, M, temp);
            result[0][0] = temp[0][0];
            result[0][1] = temp[0][1];
            result[1][0] = temp[1][0];
            result[1][1] = temp[1][1];
        }
        seq_t temp[2][2];
        A005371_matrix_mult(M, M, temp);
        M[0][0] = temp[0][0];
        M[0][1] = temp[0][1];
        M[1][0] = temp[1][0];
        M[1][1] = temp[1][1];
        n = n / 2;
    }

    return result[0][1] + (seq_t)2 * result[1][1];
}

seq_t a(idx_t n) {
    seq_t lucas_n = A005371_lucas((seq_t)n);
    return A005371_lucas(lucas_n);
}
