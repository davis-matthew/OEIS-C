/*
 * A180199  a(n) = A180201(A180201(n)).
 * https://oeis.org/A180199
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A180201(A180201(n)), where A180201(0)=0, A180201(1)=1,
 *            A180201(2*n) = 2*A180201(n) + [n even], A180201(2*n+1) =
 *            2*A180201(n) + [n odd]
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A180201_a(seq_t n)
{
    if (n < 2)
        return n;
    seq_t k = n >> 1;
    seq_t r = A180201_a(k) * 2;
    if ((n & 1) == (k & 1))
        r += 1;
    return r;
}

seq_t a(idx_t n)
{
    return A180201_a(A180201_a((seq_t)n));
}
