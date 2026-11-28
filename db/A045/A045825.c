/*
 * A045825  a(n) = A004017(n)/2.
 * https://oeis.org/A045825
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, changed
 * Formula:   a(n) = A004017(n)/2 = 8*sigma_3(n) for odd n; a(n) =
 *            8*(sigma_3(n) - sigma_3(n/2)) for even n
 * Range:     u8 n <= 3, u16 n <= 20, u32 n <= 803, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A045825_sigma3(idx_t n) {
    seq_t result = 0;
    for (idx_t d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            seq_t d_seq = (seq_t)d;
            result += d_seq * d_seq * d_seq;
            idx_t other = n / d;
            if (d != other) {
                seq_t o = (seq_t)other;
                result += o * o * o;
            }
        }
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t s3 = A045825_sigma3(n);
    if (n % 2 == 1) {
        return 8 * s3;
    }
    seq_t half = A045825_sigma3(n / 2);
    return 8 * (s3 - half);
}
