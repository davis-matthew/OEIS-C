/*
 * A105859  Numbers m such that A104647(m) = A104647(m-1) + A104647(m-2).
 * https://oeis.org/A105859
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 2 with A104647(m) = A104647(m-1) +
 *            A104647(m-2), where A104647(m) = A104647(m-1) mod m +
 *            A104647(m-2) mod m, A104647(0)=0, A104647(1)=1; found by linear
 *            scan
 * Range:     u8 n <= 56, u16 n <= 8528, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t p2 = (seq_t)0;  /* A104647(m-2) */
    seq_t p1 = (seq_t)1;  /* A104647(m-1) */
    idx_t count = 0;
    idx_t m = 1;
    while (count < n)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t cur = (p1 % mm) + (p2 % mm);
        if (cur == p1 + p2) count++;
        p2 = p1;
        p1 = cur;
    }
    return (seq_t)m;
}
