/*
 * A344442  a(n) = A332844(n) - n.
 * https://oeis.org/A344442
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A332844(n) - n, where A332844 is multiplicative with
 *            A332844(p^e) = Sum_{k=0..e} p^(k mod 2) * (1 + p^2 + ... +
 *            p^(2*floor(k/2)))
 * Range:     u8 n <= 119, u16 n <= 10080, u32 n <= 10080, u64 n <= 10080,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10080 terms through n = 10080 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A344442_prime_power(seq_t p, unsigned e)
{
    seq_t sum = 1;
    seq_t g = 1;      /* 1 + p^2 + ... + p^(2m) */
    seq_t p2m = 1;    /* p^(2m) */
    seq_t p2 = p * p;
    for (unsigned k = 1; k <= e; k++) {
        if ((k & 1) == 0) {
            p2m *= p2;
            g += p2m;
            sum += g;
        } else {
            sum += p * g;
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    idx_t m = n;
    seq_t res = 1;
    for (idx_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            res *= A344442_prime_power((seq_t)p, e);
        }
    }
    if (m > 1)
        res *= ((seq_t)m + 1);
    return res - (seq_t)n;
}
