/*
 * A122276  If b(n-1) + b(n-2) < n then a(n) = 0, otherwise a(n) = 1, where
 *          b(i) = A096535(i).
 * https://oeis.org/A122276
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor((b(n-1)+b(n-2))/n), b(i)=A096535(i): b(0)=b(1)=1,
 *            b(i)=(b(i-1)+b(i-2)) mod i
 * Range:     u8 n <= 255, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t p2 = (seq_t)1; /* b(0) */
    seq_t p1 = (seq_t)1; /* b(1) */
    for (idx_t k = 2; k < n; ++k) {
        seq_t cur = (p1 + p2) % (seq_t)k;
        p2 = p1;
        p1 = cur;
    }
    return (p1 + p2) / (seq_t)n;
}
