/*
 * A111427  Tribonacci(tetranacci(n)).
 * https://oeis.org/A111427
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A000073(A000078(n)); A000073(m) =
 *            A000073(m-1)+A000073(m-2)+A000073(m-3), A000073(0)=A000073(1)=0,
 *            A000073(2)=1; A000078(n) = sum of previous 4 terms,
 *            A000078(0)=A000078(1)=A000078(2)=0, A000078(3)=1
 * Range:     u8 n <= 7, u16 n <= 8, u32 n <= 9, u64 n <= 10, u128 n <= 11,
 *            big any n
 * Validated: full, pass, 17 terms through n = 16 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

static seq_t A000078_a(idx_t n)
{
    seq_t w = 0, x = 0, y = 0, z = 1, t;
    idx_t i;
    if (n < 3)
        return (seq_t)0;
    for (i = 3; i < n; i++) {
        t = w + x + y + z;
        w = x;
        x = y;
        y = z;
        z = t;
    }
    return z;
}

static seq_t A000073_a(seq_t n)
{
    seq_t x = 0, y = 0, z = 1;
    seq_t i;
    for (i = 0; i < n; i++) {
        seq_t t = x + y + z;
        x = y;
        y = z;
        z = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    return A000073_a(A000078_a(n));
}
