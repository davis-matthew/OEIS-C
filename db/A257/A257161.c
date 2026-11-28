/*
 * A257161  The length of the period under Zagier-reduction of the principal
 *          indefinite quadratic binary form of discriminant D(n) =
 *          A079896(n).
 * https://oeis.org/A257161
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the Zagier reduction cycle (rho(A,B,C) =
 *            (C,B',(B'^2-D)/(4C)), B' = -B mod 2C, B' > sqrt(D) minimal) of
 *            the principal form (1,B0,C0) of discriminant D = A079896(n);
 *            computed by iterating the cycle
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A257161_isqrt(seq_t x)
{
    if (x <= (seq_t)1) return x;
    seq_t low = 1, high = x >> 1;
    if (high < 1) high = 1;
    while (low <= high) {
        seq_t mid = low + (high - low) / 2;
        seq_t div = x / mid;
        if (mid <= div) low = mid + 1;
        else high = mid - 1;
    }
    return high;
}

static seq_t A257161_disc(idx_t n)
{
    idx_t found = 0;
    seq_t c = 1;
    while (true) {
        seq_t m4 = c % (seq_t)4;
        if (m4 == 0 || m4 == 1) {
            seq_t r = A257161_isqrt(c);
            if (r * r != c) {
                ++found;
                if (found == n) return c;
            }
        }
        ++c;
    }
}

seq_t a(idx_t n)
{
    seq_t D = A257161_disc(n);
    seq_t s = A257161_isqrt(D);
    seq_t B0 = s + 1;
    if ((B0 % 2) != (D % 2)) B0 = B0 + 1;
    seq_t A = 1, B = B0;
    seq_t C = (B * B - D) / 4;
    seq_t cnt = 1;
    while (true) {
        seq_t m = C * 2;
        seq_t r = (m - B % m) % m;
        seq_t Bn;
        if (r <= s) {
            seq_t t = (s + 1 - r + m - 1) / m;
            Bn = r + t * m;
        } else {
            Bn = r - ((r - s - 1) / m) * m;
        }
        seq_t An = (Bn * Bn - D) / (C * 4);
        A = C;
        B = Bn;
        C = An;
        if (A == 1 && B == B0) break;
        ++cnt;
    }
    return cnt;
}
