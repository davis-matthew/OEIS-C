/*
 * A116623  a(0)=1, a(2n) = a(n)+A000079(A000523(2n)), a(2n+1) = 3*a(n) +
 *          A000079(A000523(2n+1)+1).
 * https://oeis.org/A116623
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(0)=1, a(2n) = a(n)+2^floor(log_2(2n)), a(2n+1) =
 *            3*a(n)+2^(floor(log_2(2n+1))+1)
 * Range:     u8 n <= 22, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t v = 1;
    if (n == 0)
        return v;
    int h = 0;
    while ((n >> h) > 1)
        h++;
    for (int i = h; i >= 0; i--) {
        int b = (int)((n >> i) & 1);
        int L = h - i; /* floor(log2) of the prefix m */
        if (b == 0)
            v = v + ((seq_t)1 << L);
        else
            v = 3 * v + ((seq_t)1 << (L + 1));
    }
    return v;
}
