/*
 * A092591  Exponents m such that 1-A065395(2^m) is a power of 2, where
 *          A065395(n) = sigma(phi(n)) - phi(sigma(n)).
 * https://oeis.org/A092591
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=0, a(2..13) = 0-based small terms
 *            1,2,3,4,6,7,12,15,16,18,30,31; for n >= 14, a(n) = A000043(n-5)
 *            - 1 (Mersenne exponent minus 1, assuming only 5 Fermat primes)
 * Range:     u8 n <= 17, u16 n <= 32, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A092591_mersenne_exp[] = {
    2, 3, 5, 7, 13, 17, 19, 31, 61, 89, 107, 127, 521, 607, 1279, 2203,
    2281, 3217, 4253, 4423, 9689, 9941, 11213, 19937, 21701, 23209, 44497,
    86243, 110503, 132049, 216091, 756839, 859433, 1257787, 1398269,
    2976221, 3021377, 6972593, 13466917, 20996011, 24036583, 25964951,
    30402457, 32582657, 37156667, 42643801, 43112609, 57885161, 74207281,
    77232917, 82589933
};

seq_t a(idx_t n)
{
    static const uint16_t small_terms[13] = {0, 1, 2, 3, 4, 6, 7, 12, 15, 16, 18, 30, 31};
    if (n < 1) return 0;
    if (n <= 13) return (seq_t)small_terms[n - 1];
    idx_t k = n - 5; /* 1-based index into Mersenne exponents */
    idx_t cnt = (idx_t)(sizeof(A092591_mersenne_exp) / sizeof(A092591_mersenne_exp[0]));
    if (k > cnt) return 0;
    return (seq_t)(A092591_mersenne_exp[k - 1] - 1);
}
