/*
 * A283998  a(n) = n AND A005187(floor(n/2)), where AND is bitwise-and
 *          (A004198).
 * https://oeis.org/A283998
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n AND A005187(floor(n/2)), where A005187(m) = 2*m -
 *            popcount(m) = Sum_{k>=0} floor(m/2^k)
 * Range:     u8 n <= 257, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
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
    return (seq_t)n & A005187_a(n >> 1);
}
