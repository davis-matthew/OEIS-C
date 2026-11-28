/*
 * A190447  Positions of 1 in A190445.
 * https://oeis.org/A190447
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190445(m) = 1, where A190445(m) =
 *            floor((4m+1)*phi) - 4*floor(m*phi) - 1, phi=(1+sqrt(5))/2; found
 *            by linear search
 * Range:     u8 none, u16 n <= 7, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A190447_isqrt(seq_t x)
{
    if (x < 2)
        return x;
    seq_t r = x;
    seq_t y = (x + 1) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

/* floor(k*phi) = floor((k + floor(k*sqrt5)) / 2) */
static seq_t A190447_fphi(seq_t k)
{
    seq_t s = A190447_isqrt(k * k * (seq_t)5);
    return (k + s) / 2;
}

seq_t a(idx_t n)
{
    seq_t cnt = 0;
    seq_t target = (seq_t)n;
    seq_t m = 0;
    while (cnt < target) {
        m++;
        seq_t v = A190447_fphi(m * 4 + 1) - A190447_fphi(m) * 4 - 1;
        if (v == 1)
            cnt++;
    }
    return m;
}
