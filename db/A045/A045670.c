/*
 * A045670  Digital sum (in base 10) of numbers in base 3 of the alternate
 *          number system.
 * https://oeis.org/A045670
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A007953(A007932(n)); A007932(n) is n in bijective base 3
 *            read in decimal, so a(n) is the sum of its bijective base-3
 *            digits (each 1, 2 or 3)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t sum = 0;
    idx_t t = n;
    while (t > 0) {
        sum += (seq_t)((t - 1) % 3) + 1;
        t = (t - 1) / 3;
    }
    return sum;
}
