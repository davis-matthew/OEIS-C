/*
 * A185880  Second accumulation array of A185877, by antidiagonals.
 * https://oeis.org/A185880
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = V(r,c) = Sum_{i<=r, j<=c} i*j*(2*j^2-3*j+3*i*j-3*i+7)/6
 *            (A185878 accumulated), read by antidiagonals
 * Range:     u8 n <= 6, u16 n <= 69, u32 n <= 1275, u64 n <= 1275,
 *            u128 n <= 1275, big any n
 * Validated: full, pass, 1275 terms through n = 1275 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    idx_t d = 1;
    while ((idx_t)(d * (d + 1) / 2) < n) d++;
    idx_t pos = n - d * (d - 1) / 2;
    idx_t r = pos;
    idx_t c = d + 1 - pos;

    seq_t R = (seq_t)r, C = (seq_t)c;
    seq_t p1r = R * (R + 1) / 2;
    seq_t p1c = C * (C + 1) / 2;
    seq_t p2r = R * (R + 1) * (2 * R + 1) / 6;
    seq_t p2c = C * (C + 1) * (2 * C + 1) / 6;
    seq_t p3c = p1c * p1c;

    seq_t pos_part = 2 * p1r * p3c + 3 * p2r * p2c + 7 * p1r * p1c;
    seq_t neg_part = 3 * p1r * p2c + 3 * p2r * p1c;
    return (pos_part - neg_part) / 6;
}
