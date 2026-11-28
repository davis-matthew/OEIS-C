/*
 * A335692  Inverse BINOMIAL transform of A335691.
 * https://oeis.org/A335692
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = n! * A000904(n-2) for n >= 2, with a(0) = 1, a(1) = -1,
 *            a(2) = 2; A000904(k) = (k+1)*A000904(k-1) + (k+2)*A000904(k-2) +
 *            A000904(k-3), A000904(1)=0, A000904(2)=3, A000904(3)=13
 * Range:     i8 n <= 4, i16 n <= 5, i32 n <= 8, i64 n <= 13, i128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A000904_a(idx_t n) {
    if (n == 1) return 0;
    if (n == 2) return 3;
    if (n == 3) return 13;

    seq_t a1 = 0;
    seq_t a2 = 3;
    seq_t a3 = 13;

    for (idx_t i = 4; i <= n; i++) {
        seq_t result = (seq_t)(i + 1) * a3 + (seq_t)(i + 2) * a2 + a1;
        a1 = a2;
        a2 = a3;
        a3 = result;
    }
    return a3;
}

seq_t a(idx_t n)
{
    if (n == 0) return 1;
    if (n == 1) return -1;
    if (n == 2) return 2;

    seq_t r = A000904_a(n - 2);
    for (idx_t i = 2; i <= n; i++) {
        r = r * (seq_t)i;
    }
    return r;
}
