/*
 * A360136  a(n) = 1 + A026430(A026430(n)).
 * https://oeis.org/A360136
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 1 + A026430(A026430(n)), where A026430(m) = m + #{k < m :
 *            Thue-Morse t(k) = 1}
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static unsigned a360136_parity(seq_t x)
{
    unsigned p = 0;
    while (x > 0) {
        p ^= (unsigned)(x & 1);
        x >>= 1;
    }
    return p;
}

static seq_t a360136_A026430(seq_t m)
{
    if ((m & 1) == 0) {
        return m + m / 2;
    }
    return m + (m - 1) / 2 + (seq_t)a360136_parity(m - 1);
}

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    return (seq_t)1 + a360136_A026430(a360136_A026430(x));
}
