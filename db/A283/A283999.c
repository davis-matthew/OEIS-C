/*
 * A283999  a(n) = A005187(n) XOR A006068(n), where XOR is bitwise-xor
 *          (A003987).
 * https://oeis.org/A283999
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A005187(n) XOR A006068(n), where A005187(n) = Sum_{k>=0}
 *            floor(n/2^k) and A006068(n) = n XOR floor(n/2) XOR floor(n/4)
 *            XOR
 * Range:     u8 n <= 128, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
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

static seq_t A006068_a(idx_t n) {
    seq_t result = (seq_t)n;
    seq_t shifted = (seq_t)n;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

seq_t a(idx_t n) {
    return A005187_a(n) ^ A006068_a(n);
}
