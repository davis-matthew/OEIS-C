/*
 * A323908  Reversing binary representation of A004718, Per Nørgård's
 *          "infinity sequence".
 * https://oeis.org/A323908
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A048724(-A004718(n)) if A004718(n) <= 0, else
 *            A065621(A004718(n)); A004718(2n) = -A004718(n), A004718(2n+1) =
 *            A004718(n)+1, A004718(0) = 0; A048724(m) = m XOR 2m; A065621(m)
 *            = m XOR ((m - lowbit(m)) << 1)
 * Range:     u8 n <= 65536, u16 n <= 65536, u32 n <= 65536, u64 n <= 65536,
 *            u128 n <= 65536, big any n
 * Validated: full, pass, 65537 terms through n = 65536 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static long long A004718_val(idx_t n) {
    long long r = 0;
    for (int i = 63; i >= 0; i--) {
        if ((n >> i) & 1) r += 1;
        else r = -r;
    }
    return r;
}

seq_t a(idx_t n) {
    long long v = A004718_val(n);
    if (v <= 0) {
        seq_t m = (seq_t)(-v);
        return m ^ (m << 1);
    } else {
        seq_t m = (seq_t)v;
        seq_t low = m & (seq_t)(0 - m);
        return m ^ ((m - low) << 1);
    }
}
