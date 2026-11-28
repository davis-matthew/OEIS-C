/*
 * A323300  Number of ways to fill a matrix with the parts of the integer
 *          partition with Heinz number n.
 * https://oeis.org/A323300
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A008480(n) * A000005(A001222(n))
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A323300_binom(idx_t n, idx_t k)
{
    seq_t r = 1;
    idx_t i;
    if (k > n - k) k = n - k;
    for (i = 1; i <= k; i++) {
        r = r * (seq_t)(n - k + i) / (seq_t)i;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t res = 1;
    idx_t sum = 0;
    idx_t m = n;
    idx_t p;

    if (m <= 1) return (seq_t)1;

    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            idx_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            sum += e;
            res *= A323300_binom(sum, e);
        }
    }
    if (m > 1) {
        sum += 1;
        res *= (seq_t)sum;
    }

    /* number of divisors of sum (= bigomega(n)) */
    idx_t d = 0, q;
    for (q = 1; q <= sum; q++) {
        if (sum % q == 0) d++;
    }
    return res * (seq_t)d;
}
