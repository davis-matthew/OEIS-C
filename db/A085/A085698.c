/*
 * A085698  Row sums of A087074.
 * https://oeis.org/A085698
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = (A000522(n^2) + 2*A000522(n) + 5)/8 if n is even,
 *            (A000522(n^2) + 4*A000522(n) + 6)/8 if n is odd, where
 *            A000522(m) = m*A000522(m-1) + 1, A000522(0) = 1
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 9 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A000522_a(idx_t n) {
    seq_t result = 1;
    for (idx_t i = 1; i <= n; i++) {
        result = (seq_t)i * result + 1;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t big = A000522_a(n * n);
    seq_t small = A000522_a(n);
    seq_t num;
    if ((n & 1) == 0) {
        num = big + (seq_t)2 * small + (seq_t)5;
    } else {
        num = big + (seq_t)4 * small + (seq_t)6;
    }
    return num / 8;
}
