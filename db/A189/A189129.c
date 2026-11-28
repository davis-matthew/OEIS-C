/*
 * A189129  Zero-one sequence based on the sequence (5n-3):
 *          a(A016873(k))=a(k); a(A047207(k))=1-a(k), a(1)=0.
 * https://oeis.org/A189129
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; a(5k-3) = a(k); otherwise n is the k-th term of
 *            {1,3,4,5,6,8,...} (A047207 shifted), a(n) = 1 - a(k)
 * Range:     u8 n <= 135, u16 n <= 135, u32 n <= 135, u64 n <= 135,
 *            u128 n <= 135, big any n
 * Validated: partial, pass, 135 terms through n = 135 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    unsigned flip = 0;
    while (n > 1) {
        if (n % 5 == 2) {
            n = (n + 3) / 5;
        } else {
            n = n - (n + 3) / 5;
            flip ^= 1;
        }
    }
    return (seq_t)(1u ^ flip);
}
