/*
 * A374041  a(n) = 1 if A276085(n) and A328768(n) are both multiples of 3,
 *          otherwise 0, where A276085 is the primorial base log-function, and
 *          A328768 is the first primorial based variant of arithmetic
 *          derivative.
 * https://oeis.org/A374041
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [e2 == e3 (mod 3)] * [D(n) == 0 (mod 3)], where e2, e3
 *            are the exponents of 2 and 3 in n, and D(n) = (n/2)*e2 +
 *            2*(n/3)*e3 (mod 3), since A328768(p) is a multiple of 3 for
 *            every prime p >= 5
 * Range:     u8 n <= 100000, u16 n <= 100000, u32 n <= 100000,
 *            u64 n <= 100000, u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n;
    unsigned e2 = 0, e3 = 0;
    while (t != 0 && (t & 1u) == 0) { e2++; t >>= 1; }
    t = (uint64_t)n;
    while (t != 0 && t % 3 == 0) { e3++; t /= 3; }

    if ((e2 % 3) != (e3 % 3)) return (seq_t)0;

    uint64_t d = 0;
    if (e2 > 0) d += (((uint64_t)n / 2) % 3) * (e2 % 3);
    if (e3 > 0) d += 2 * ((((uint64_t)n / 3) % 3) * (e3 % 3));
    return (seq_t)((d % 3) == 0 ? 1 : 0);
}
