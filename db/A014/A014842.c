/*
 * A014842  Difference between A014837 and A014841.
 * https://oeis.org/A014842
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014837(n) - A014841(n) = Sum_{b=2..n-1} (s_b(n) -
 *            (s_b(n) mod b)), where s_b(n) is the digit sum of n in base b
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A014842_term(idx_t n, idx_t b)
{
    idx_t m = n;
    seq_t s = 0;
    while (m > 0) {
        s += (seq_t)(m % b);
        m /= b;
    }
    return s - s % (seq_t)b;
}

seq_t a(idx_t n)
{
    if (n < 3) return 0;
    seq_t total = 0;
    for (idx_t b = 2; b < n; ++b) {
        total += A014842_term(n, b);
    }
    return total;
}
