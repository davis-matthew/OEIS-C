/*
 * A033312  a(n) = n! - 1.
 * https://oeis.org/A033312
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, changed
 * Formula:   a(n) = n! - 1
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 34,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n) {
    seq_t res = 1;
    for (idx_t i = 2; i <= n; ++i) {
        res *= (seq_t)i;
    }
    res -= 1;
    return res;
}
