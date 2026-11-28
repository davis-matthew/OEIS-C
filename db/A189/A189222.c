/*
 * A189222  Zero-one sequence based on the sequence (3n): a(A008585(k))=a(k);
 *          a(A001651(k))=1-a(k), a(1)=0, a(2)=0.
 * https://oeis.org/A189222
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=a(2)=1 (as the listed terms show); a(3k)=a(k); for n not
 *            divisible by 3, a(n)=1-a(n-floor(n/3))
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    unsigned flips = 0;
    while (n > 2) {
        if (n % 3 == 0) {
            n /= 3;
        } else {
            n = n - n / 3;
            flips ^= 1u;
        }
    }
    return (seq_t)(1u ^ flips);
}
