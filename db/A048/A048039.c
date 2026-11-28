/*
 * A048039  Duplicate of A047194.
 * https://oeis.org/A048039
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = Sum_{k=1..floor(n/3)} binomial(floor(n/3), k) *
 *            binomial(n-floor(n/3), 2k)
 * Range:     i8 n <= 9, i16 n <= 17, i32 n <= 33, i64 n <= 33, i128 n <= 33,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 33 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A047194_a(idx_t n)
{
    idx_t m = n / 3;
    idx_t N2 = n - m;
    seq_t comb_m = 1;
    seq_t comb_n = 1;
    seq_t sum = 0;

    for (idx_t k = 1; k <= m; ++k) {
        comb_m = comb_m * (seq_t)(m - k + 1) / (seq_t)k;

        comb_n = comb_n * (seq_t)(N2 - (2 * k - 2)) / (seq_t)(2 * k - 1);
        comb_n = comb_n * (seq_t)(N2 - (2 * k - 1)) / (seq_t)(2 * k);

        sum += comb_m * comb_n;
    }

    return sum;
}

seq_t a(idx_t n)
{
    return A047194_a(n);
}
