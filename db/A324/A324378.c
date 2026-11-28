/*
 * A324378  a(n) = A000265(1+A005187(n)).
 * https://oeis.org/A324378
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000265(1+A005187(n)), where A005187(n) = Sum_{k>=0}
 *            floor(n/2^k) and A000265(m) = odd part of m
 * Range:     u8 n <= 127, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A324378_oddpart(seq_t m) {
    if (m == 0) return (seq_t)0;
    while ((m & 1) == 0)
        m >>= 1;
    return m;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t p = n;
    while (p > 0) {
        s += (seq_t)p;
        p >>= 1;
    }
    return A324378_oddpart(s + 1);
}
