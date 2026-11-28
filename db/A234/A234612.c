/*
 * A234612  Self-inverse permutation of nonnegative integers, "blue-gray"
 *          code: a(n) = A003188(A193231(n)).
 * https://oeis.org/A234612
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003188(A193231(n)), where A193231 substitutes x+1 for x
 *            in the GF(2) polynomial with binary coding n, and A003188(m) = m
 *            XOR floor(m/2)
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A193231_a(idx_t n)
{
    seq_t res  = 0;
    seq_t mask = 1;
    idx_t t = n;

    while (t) {
        if (t & 1)
            res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

static seq_t A003188_a(seq_t m)
{
    return m ^ (m >> 1);
}

seq_t a(idx_t n)
{
    return A003188_a(A193231_a(n));
}
