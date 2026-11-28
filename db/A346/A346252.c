/*
 * A346252  a(n) = A342002(A328622(n)).
 * https://oeis.org/A346252
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = A342002(A328622(n)); write n in primorial base, double
 *            every digit except the lowest modulo its prime, then a = rad *
 *            Sum d_i/p_i over the new digits d_i (exponents of p_i)
 * Range:     u8 n <= 38, u16 n <= 2558, u32 n <= 13860, u64 n <= 13860,
 *            u128 n <= 13860, big any n
 * Validated: full, pass, 13861 terms through n = 13860 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    static const unsigned pr[] = {
        2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u,
        31u, 37u, 41u, 43u, 47u, 53u, 59u, 61u, 67u, 71u,
        73u, 79u, 83u, 89u, 97u, 101u, 103u, 107u, 109u, 113u
    };
    unsigned digits[30];
    size_t len = 0;
    idx_t t = n;

    while (t > 0 && len < 30) {
        unsigned p = pr[len];
        unsigned d = (unsigned)(t % p);
        t /= p;
        if (len >= 1) d = (2u * d) % p;
        digits[len++] = d;
    }

    seq_t rad = 1;
    for (size_t i = 0; i < len; ++i)
        if (digits[i] > 0) rad *= (seq_t)pr[i];

    seq_t result = 0;
    for (size_t i = 0; i < len; ++i) {
        if (digits[i] == 0) continue;
        result += (rad / (seq_t)pr[i]) * (seq_t)digits[i];
    }
    return result;
}
