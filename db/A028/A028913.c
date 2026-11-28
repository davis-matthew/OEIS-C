/*
 * A028913  First differences of A007952.
 * https://oeis.org/A028913
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007952(n+1) - A007952(n), where A007952(m) is computed
 *            by i = 0; for j = m down to 1: i = 1 + i + floor(i/j)
 * Range:     u8 n <= 55, u16 n <= 905, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A007952_a(idx_t n) {
    seq_t i = 0;
    for (idx_t j = n; j > 0; j--) {
        i = 1 + i + i / (seq_t)j;
    }
    return i;
}

seq_t a(idx_t n) {
    return A007952_a(n + 1) - A007952_a(n);
}
