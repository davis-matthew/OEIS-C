/*
 * A283981  a(n) = A029931(n) - A280700(n).
 * https://oeis.org/A283981
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A029931(n) - A280700(n), where A029931(n) = sum of (i+1)
 *            over set bits i of n, and A280700(n) = popcount(2n -
 *            popcount(n))
 * Range:     u8 n <= 128, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8193 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A029931_a(idx_t n)
{
    seq_t sum = 0;
    idx_t pos = 1;
    while (n) {
        if (n & 1)
            sum += (seq_t)pos;
        n >>= 1;
        pos++;
    }
    return sum;
}

static seq_t A280700_a(idx_t n)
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
    return A029931_a(n) - A280700_a(n);
}
