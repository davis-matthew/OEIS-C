/*
 * A128806  a(n) = A001316(n) + A046092(n).
 * https://oeis.org/A128806
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001316(n) + A046092(n) = 2^A000120(n) + 2*n*(n+1)
 * Range:     u8 n <= 10, u16 n <= 180, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A001316_a(idx_t n) {
    return (seq_t)1 << __builtin_popcountll(n);
}

static seq_t A046092_a(idx_t n)
{
    seq_t sn = (seq_t)n;
    return sn * (sn + (seq_t)1) * (seq_t)2;
}

seq_t a(idx_t n) {
    return A001316_a(n) + A046092_a(n);
}
