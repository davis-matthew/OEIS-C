/*
 * A257126  a(n) = A055938(n) - A005187(n).
 * https://oeis.org/A257126
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A055938(n) - A005187(n), with A005187(n) = 2n -
 *            popcount(n); A055938(n) = (n-1) + m, where m is the least m with
 *            m - popcount(m) >= n
 * Range:     u8 n <= 247, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static unsigned pc_helper_A257126(seq_t x)
{
    unsigned c = 0;
    while (x > 0) {
        c += (unsigned)(x & 1);
        x >>= 1;
    }
    return c;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t m = N;
    while (m - (seq_t)pc_helper_A257126(m) < N) m++;
    return m + (seq_t)pc_helper_A257126(N) - N - 1;
}
