/*
 * A234613  Self-inverse permutation of nonnegative integers, "gray-blue"
 *          code: a(n) = A193231(A003188(n)).
 * https://oeis.org/A234613
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A193231(A003188(n)) = A006068(A193231(n)); Gray code
 *            n^(n>>1), then substitute x+1 for x in GF(2) polynomial
 * Range:     u8 n <= 255, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A234613_blue(seq_t n)
{
    seq_t res  = 0;
    seq_t mask = 1;
    seq_t t = n;

    while (t != 0) {
        if ((t & 1) != 0)
            res ^= mask;
        mask = (mask << 1) ^ mask;
        t >>= 1;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t g = (seq_t)n;
    g = g ^ (g >> 1);
    return A234613_blue(g);
}
