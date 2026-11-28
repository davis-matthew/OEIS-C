/*
 * A049799  a(n) = Sum_{k = 3..n} T(n,k), where the array T is A049801.
 * https://oeis.org/A049799
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=3..n} (n mod floor(k/3)) = 3*Sum_{d=1..D-1} (n mod
 *            d) + (n-3D+1)*(n mod D), D = floor(n/3)
 * Range:     u8 n <= 58, u16 n <= 933, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    if (n < 3) return 0;
    idx_t D = n / 3;
    seq_t s = 0;
    for (idx_t d = 1; d < D; d++) {
        s += (seq_t)(n % d);
    }
    s = s * 3;
    s += (seq_t)(n - 3 * D + 1) * (seq_t)(n % D);
    return s;
}
