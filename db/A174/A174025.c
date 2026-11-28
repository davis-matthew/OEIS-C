/*
 * A174025  Inverse permutation to A003100.
 * https://oeis.org/A174025
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   inverse of A003100 (decimal Gray code): with g = a(n), process
 *            digits of g from the top; the top digit is kept, and each later
 *            digit d becomes 9-d if the inverse of the higher-order part is
 *            odd, else d
 * Range:     u8 n <= 249, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A174025_inv(seq_t g) {
    if (g < 10) {
        return g;
    }
    seq_t h = A174025_inv(g / 10);
    seq_t last = g % 10;
    if (h % 2 == 1) {
        return h * 10 + (9 - last);
    }
    return h * 10 + last;
}

seq_t a(idx_t n) {
    return A174025_inv((seq_t)n);
}
