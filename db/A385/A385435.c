/*
 * A385435  Row sums of A385434.
 * https://oeis.org/A385435
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(2n) = A051638(n), a(2n+1) = 2*A051638(n); A051638(m) = 2^r *
 *            (3^(s+1)-1)/2, r,s = number of base-3 digits of m equal to 1, 2
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A051638_a(idx_t m)
{
    idx_t r = 0, s = 0;
    while (m != 0) {
        idx_t d = m % 3;
        if (d == 1) ++r;
        else if (d == 2) ++s;
        m /= 3;
    }
    seq_t p3 = 3;
    for (idx_t i = 0; i < s; ++i) p3 *= 3;
    seq_t res = (p3 - 1) / 2;
    for (idx_t i = 0; i < r; ++i) res *= 2;
    return res;
}

seq_t a(idx_t n)
{
    seq_t v = A051638_a(n / 2);
    if (n & 1) v *= 2;
    return v;
}
