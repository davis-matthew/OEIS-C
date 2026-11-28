/*
 * A033169  Erroneous version of A002464.
 * https://oeis.org/A033169
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A002464(n) for n != 6, and a(6) = 94 (the erroneous
 *            term); * A002464(n) = (n+1)*A002464(n-1) - (n-2)*A002464(n-2) -
 *            (n-5)*A002464(n-3) * + (n-3)*A002464(n-4), A002464(0)=1,
 *            A002464(1)=1, * A002464(2)=0, A002464(3)=0
 * Range:     i8 n <= 6, i16 n <= 6, i32 n <= 6, i64 n <= 6, i128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A002464_a(idx_t n) {
    if (n == 0 || n == 1) return 1;
    if (n == 2 || n == 3) return 0;

    seq_t vals[4] = {1, 1, 0, 0};

    for (idx_t i = 4; i <= n; i++) {
        seq_t coeff1 = (seq_t)(i + 1);
        seq_t coeff2 = (seq_t)(i - 2);
        seq_t coeff4 = (seq_t)(i - 3);

        seq_t ai = coeff1 * vals[3];
        ai -= coeff2 * vals[2];

        if (i >= 5) {
            seq_t coeff3 = (seq_t)(i - 5);
            ai -= coeff3 * vals[1];
        } else {
            ai += vals[1];
        }

        ai += coeff4 * vals[0];

        vals[0] = vals[1];
        vals[1] = vals[2];
        vals[2] = vals[3];
        vals[3] = ai;
    }

    return vals[3];
}

seq_t a(idx_t n) {
    if (n == 6) return 94; /* the erroneous term distinguishing this entry */
    return A002464_a(n);
}
