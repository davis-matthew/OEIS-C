/*
 * A001477  The nonnegative integers.
 * https://oeis.org/A001477
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  core, nonn, easy, mult, tabl
 * Formula:   a(n) = n
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 500000, u64 n <= 500000,
 *            u128 n <= 500000, big any n
 * Validated: full, pass, 500001 terms through n = 500000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n) {
    return (seq_t)n;
}
