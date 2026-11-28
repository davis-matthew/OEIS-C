/*
 * A053841  (Sum of digits of n written in base 6) modulo 6.
 * https://oeis.org/A053841
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = (sum of the base‑6 digits of n) modulo 6
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    seq_t sum = 0;
    while (n != 0) {
        sum += (seq_t)(n % 6);
        n /= 6;
    }
    return sum % 6;
}
