/*
 * A249352  (A007559(n+1)^2-1)/9, where A007559(n) = 1*4*7*...*(3n-2).
 * https://oeis.org/A249352
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A007559(n+1)^3 - 1)/9, A007559(n) = Product_{k=0..n-1}
 *            (3k+1); with m = (A007559(n+1)-1)/3, a(n) = m*(3m^2+3m+1)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 3, u64 n <= 6, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 10 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A007559_a(idx_t n) {
    seq_t result = 1;
    for (idx_t k = 0; k < n; k++) {
        result *= (3 * k + 1);
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t p = A007559_a(n + 1);
    seq_t m = (p - 1) / 3;
    return m * (3 * m * m + 3 * m + 1);
}
