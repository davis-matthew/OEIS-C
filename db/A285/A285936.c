/*
 * A285936  Number of rotations of the digits in n produced by n * x/y where x
 *          != y.
 * https://oeis.org/A285936
 *
 * Offset:    10    (a(10) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = number of distinct rotations of the decimal digits of n
 *            (excluding the trivial rotation and those that start with a
 *            zero) that share a nontrivial common divisor with n
 * Range:     u8 n <= 104, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 9991 terms through n = 10000 (2026-11-22)
 * Helpers:   gcd, num_digits0
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "../utils/gcd.h"
#include "../utils/num_digits0.h"

/* Precomputed powers of 10 up to 10^19 (fits in uint64_t).  */
static const uint64_t POW10[20] = {
    1ULL,          10ULL,          100ULL,          1000ULL,
    10000ULL,      100000ULL,      1000000ULL,      10000000ULL,
    100000000ULL,  1000000000ULL,  10000000000ULL,  100000000000ULL,
    1000000000000ULL, 10000000000000ULL, 100000000000000ULL,
    1000000000000000ULL, 10000000000000000ULL,
    100000000000000000ULL, 1000000000000000000ULL
};

seq_t a(idx_t n)
{
    if (n < 10)   /* sequence offset starts at 10 */
        return 0;

    uint64_t d = num_digits0(n);           /* number of decimal digits */
    seq_t count = 0;
    uint64_t seen[20];
    unsigned ns = 0;
    for (uint64_t k = 1; k < d; ++k) {
        uint64_t low  = n % POW10[k];
        uint64_t high = n / POW10[k];

        /* rotate: move last k digits to the front */
        __uint128_t temp = (__uint128_t)low * POW10[d - k] + high;
        uint64_t m = (uint64_t)temp;

        if (m == n)                 /* exclude the unchanged rotation */
            continue;
        if (m < POW10[d - 1])      /* exclude rotations with leading zero */
            continue;

        /* each distinct rotation once (1212 has the one rotation 2121, which
           the old loop counted twice) */
        {
            unsigned s;
            for (s = 0; s < ns && seen[s] != m; s++) ;
            if (s < ns) continue;
            seen[ns++] = m;
        }
        seq_t g = gcd((seq_t)n, (seq_t)m);
        if (g > (seq_t)1)
            count++;
    }
    return count;
}
