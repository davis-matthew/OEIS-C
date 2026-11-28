/*
 * A092139  Duplicate of A084558.
 * https://oeis.org/A092139
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(0) = 0; for n >= 1: a(n) = largest m such that n >= m!
 *            (duplicate of A084558)
 * Range:     i8 n <= 34, i16 n <= 34, i32 n <= 34, i64 n <= 34, i128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A084558_a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    seq_t n_val = (seq_t)n;
    seq_t fact = (seq_t)1;
    seq_t m = (seq_t)1;

    while (fact <= n_val) {
        m += 1;
        fact *= m;
    }

    return m - 1;
}

seq_t a(idx_t n)
{
    return A084558_a(n);
}
