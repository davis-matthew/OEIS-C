/*
 * A135801  Fourth column (k=3) of triangle A134832 (circular succession
 *          numbers).
 * https://oeis.org/A135801
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = binomial(n+3,3)*A000757(n), with A000757(n) =
 *            (n-2)*A000757(n-1) + (n-1)*A000757(n-2) - (-1)^n, A000757(0)=1,
 *            A000757(1)=0, A000757(2)=0
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 19, u128 n <= 32,
 *            big any n
 * Validated: full, pass, 447 terms through n = 446 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A000757_a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 0;
    if (n == 2) return 0;

    seq_t a_prev2 = 0;
    seq_t a_prev1 = 0;

    for (idx_t i = 3; i <= n; i++) {
        seq_t a_i = (seq_t)(i - 2) * a_prev1 + (seq_t)(i - 1) * a_prev2;
        if (i & 1) {
            a_i = a_i + 1;
        } else {
            a_i = a_i - 1;
        }
        a_prev2 = a_prev1;
        a_prev1 = a_i;
    }
    return a_prev1;
}

seq_t a(idx_t n) {
    seq_t v = A000757_a(n);
    if (v == 0) return 0;
    seq_t b = ((seq_t)n + 3) * ((seq_t)n + 2) / 2;
    b = b * ((seq_t)n + 1) / 3;
    return b * v;
}
