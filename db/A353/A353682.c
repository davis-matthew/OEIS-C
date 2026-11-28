/*
 * A353682  a(n) = 1 if phi(sigma(n)) >= phi(n), otherwise 0.
 * https://oeis.org/A353682
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 if phi(sigma(n)) >= phi(n), otherwise 0
 * Range:     u8 n <= 107, u16 n <= 17639, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-20)
 * Helpers:   totient, totient_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/totient.h"
#include "../utils/totient_seq.h"

/* Compute σ(i) by trial division up to √i. */
static seq_t sigma_of(idx_t n)
{
    seq_t sum = (seq_t)0;
    for (idx_t d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            sum += (seq_t)d;
            idx_t d2 = n / d;
            if (d2 != d)
                sum += (seq_t)d2;
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t sigma = sigma_of(n);          /* σ(n) */
    seq_t phisigma = totient_seq(sigma);  /* φ(σ(n)) */
    seq_t phin = totient(n);               /* φ(n)   */
    return (phisigma >= phin) ? (seq_t)1 : (seq_t)0;
}
