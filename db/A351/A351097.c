/*
 * A351097  Difference between {the maximal digit value in primorial base
 *          expansion of the arithmetic derivative of n} and {the maximal
 *          exponent in the prime factorization of n}.
 * https://oeis.org/A351097
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   not stated
 * Range:     i8 n <= 30030, i16 n <= 30030, i32 n <= 30030, i64 n <= 30030,
 *            i128 n <= 30030, big any n
 * Validated: full, pass, 30030 terms through n = 30030 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/*  OEIS A351097
    a(n) = A328390(n) - A051903(n)
    = (maximum digit in the primorial‑base expansion of the arithmetic
      derivative of n)  –  (maximum exponent in the prime factorisation of n)
    This implementation uses trial division with a small prime table
    and the greedy algorithm for primorial base conversion.  It is
    O(π(√n)) per call and works for n up to about 10000 in far
    less than 2 s. */

#include <stddef.h>
#include <stdint.h>


/* compute the arithmetic derivative of n
   and simultaneously find the maximal exponent in its factorisation. */
static void arith_derivative_and_maxexp(uint64_t n, uint64_t *deriv, unsigned *max_exp)
{
    uint64_t d = 0;
    unsigned max_e = 0;
    uint64_t temp = n;

    for (uint64_t p = 2; p * p <= temp; ++p) {   /* trial division, any n */
        unsigned e = 0;
        while (temp % p == 0) {
            temp /= p;
            ++e;
        }
        if (e) {
            if (e > max_e) max_e = e;
            d += (uint64_t)e * (n / p);
        }
    }
    if (temp > 1) {        /* remaining prime factor */
        if (1 > max_e) max_e = 1;
        d += n / temp;
    }
    *deriv = d;
    *max_exp = max_e;
}

/* maximum digit in the primorial‑base expansion of x.
   weights[i] = product of the first i primes (weights[0] = 1). */
static unsigned max_digit_primorial_base(uint64_t x)
{
    /* store the weights that are ≤ x */
    uint64_t weights[32];
    size_t wcnt = 0;
    weights[wcnt++] = 1ULL;          /* weight[0] */

    /* primorials <= x (x < 2^64 needs at most 15 of them) */
    for (uint64_t p = 2; wcnt < sizeof(weights)/sizeof(weights[0]); ++p) {
        int pr = 1;
        for (uint64_t q = 2; q * q <= p; ++q) if (p % q == 0) { pr = 0; break; }
        if (!pr) continue;
        if (weights[wcnt - 1] > x / p) break;
        weights[wcnt] = weights[wcnt - 1] * p;
        wcnt++;
    }

    unsigned max_digit = 0;
    uint64_t rem = x;
    /* greedy extraction from most significant weight */
    for (int i = (int)wcnt - 1; i >= 0; --i) {
        uint64_t w = weights[i];
        unsigned digit = (unsigned)(rem / w);  /* digit < prime(i+1) by construction */
        if (digit > max_digit) max_digit = digit;
        rem -= (uint64_t)digit * w;
    }
    return max_digit;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;          /* out of range, return 0 */

    uint64_t n_u = (uint64_t)n;
    uint64_t deriv;
    unsigned max_exp;
    arith_derivative_and_maxexp(n_u, &deriv, &max_exp);

    unsigned max_digit = max_digit_primorial_base(deriv);

    return (seq_t)max_digit - (seq_t)max_exp;
}
