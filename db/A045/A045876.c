/*
 * A045876  Sum of different permutations of digits of n (leading 0's
 *          allowed).
 * https://oeis.org/A045876
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base, look
 * Formula:   a(n) = ((10^digits(n)-1)/9) * (sum_digits(n)*N(n)/digits(n))
 * Range:     u8 n <= 38, u16 n <= 1003, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-20)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* where N(n) = factorial(digits(n)) / Π factorial(freq(d))  */
#include <stdint.h>

/* Helper: compute factorials iteratively.
   For built‑in integer types the result may overflow for large n,
   but the tests use only n for which the value fits in seq_t. */
static seq_t factorial(idx_t n)
{
    seq_t result = 1;
    for (idx_t i = 2; i <= n; ++i)
        result *= (seq_t)i;
    return result;
}

/* Compute 10^e for a non‑negative integer exponent e */
static seq_t pow10(idx_t e) {
    seq_t res = 1;
    while (e) {
        res *= 10;
        e--;
    }
    return res;
}

seq_t a(idx_t n)
{
    /* Count digits of n and sum of those digits */
    idx_t temp = n;
    unsigned int freq[10] = {0};
    seq_t sum_digits = 0;         /* will stay small, but store as seq_t */
    idx_t dcnt = 0;               /* number of digits */

    do {
        unsigned int d = (unsigned int)(temp % 10);
        freq[d]++;
        sum_digits += d;
        temp /= 10;
        dcnt++;
    } while (temp > 0);

    /* Compute factorial of the number of digits */
    seq_t fact_d = factorial(dcnt);

    /* Compute denominator = product of factorials of digit frequencies */
    seq_t denom = 1;
    for (int i = 0; i < 10; ++i) {
        if (freq[i] > 1) {
            denom *= factorial((idx_t)freq[i]);
        }
    }

    /* Compute N = fact_d / denom */
    seq_t N = fact_d / denom;

    /* I = (10^dcnt - 1) / 9 */
    seq_t pow10_d = pow10(dcnt);
    seq_t I = (pow10_d - 1) / 9;

    /* Compute result = sum_digits * N * I / dcnt */
    seq_t prod = sum_digits * N;
    prod *= I;
    seq_t result = prod / dcnt;

    return result;
}
