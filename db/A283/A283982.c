/*
 * A283982  a(0) = 0, and for n > 0, a(n) = A070939(n) - A280700(n).
 * https://oeis.org/A283982
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; for n > 0, a(n) = A070939(n) - A280700(n), where
 *            A070939(n) = bit length of n and A280700(n) = popcount(2n -
 *            popcount(n))
 * Range:     u8 n <= 128, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A283982_len(idx_t n)
{
    seq_t bits = 0;
    idx_t t = n;
    while (t) {
        ++bits;
        t >>= 1;
    }
    return bits;
}

static seq_t A283982_w(idx_t n)
{
    seq_t pc = 0;
    idx_t m = n;
    while (m) {
        pc += (seq_t)(m & 1);
        m >>= 1;
    }
    seq_t v = (seq_t)n * 2 - pc;
    seq_t c = 0;
    while (v > 0) {
        c += (v & 1);
        v >>= 1;
    }
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    return A283982_len(n) - A283982_w(n);
}
