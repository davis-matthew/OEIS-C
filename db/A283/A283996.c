/*
 * A283996  a(n) = n OR A005187(floor(n/2)), where OR is bitwise-or (A003986).
 * https://oeis.org/A283996
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n OR A005187(floor(n/2)), where A005187(m) = Sum_{k>=0}
 *            floor(m/2^k)
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A005187_a(idx_t n) {
    seq_t result = 0;
    seq_t power = (seq_t)n;
    while (power > 0) {
        result += power;
        power >>= 1;
    }
    return result;
}

seq_t a(idx_t n) {
    return (seq_t)n | A005187_a(n >> 1);
}
