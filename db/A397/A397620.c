/*
 * A397620  a(n) = Sum_{d | n^3} d^3 * lambda(d) / Sum_{d | n^3} d *
 *          lambda(d), where lambda(n) denotes Liouville's function
 *          A008836(n).
 * https://oeis.org/A397620
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult, easy, new
 * Formula:   multiplicative with a(p^e) = (1 + (-p)^(3e+1) + p^(6e+2)) / (p^2 - p + 1); the divisor is
 *            odd, so fixed widths multiply by its inverse mod 2^128 (exact), the big build divides
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 37, u64 n <= 1469,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A397620_t(uint64_t p, uint64_t e)
{
    seq_t P = (seq_t)p, p1 = 1, p2;
    for (uint64_t i = 0; i < 3 * e + 1; i++) p1 *= P;
    p2 = p1 * p1;                                   /* p^(6e+2) */
    seq_t num = (e & 1) ? p2 + 1 + p1 : p2 + 1 - p1;
    uint64_t den = p * p - p + 1;
#ifdef __cplusplus
    return num / (seq_t)den;
#else
    unsigned __int128 inv = den;                    /* den odd: Newton iteration for den^-1 mod 2^128 */
    for (int i = 0; i < 7; i++) inv *= 2 - (unsigned __int128)den * inv;
    return num * (seq_t)inv;
#endif
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t res = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        uint64_t e = 0;
        while (m % p == 0) { m /= p; e++; }
        res *= A397620_t(p, e);
    }
    return res;
}
