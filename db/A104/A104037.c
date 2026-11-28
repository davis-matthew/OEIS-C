/*
 * A104037  Numbers of primes between two sexy primes.
 * https://oeis.org/A104037
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   not stated
 * Range:     u8 n <= 7316, u16 n <= 7387, u32 n <= 7405, u64 n <= 7267,
 *            u128 n <= 7318, big n <= 7195
 * Validated: full, timeout, 7195 terms through n = 7195 (2026-11-20)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/*
 * Sequence A104037: Number of primes between the n-th sexy prime pair (p,p+6).
 * Implementation: iterate over integers, test primality using is_prime,
 * count sexy prime pairs, and when the n-th pair is found, count how many
 * primes lie strictly between p and p+6.
 */
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;          /* offset 1; defensive */
    idx_t          count_pairs = 0;        /* number of sexy pairs seen so far */
    idx_t          p = 5;                  /* smallest possible first prime of a pair */

    while (1)
    {
        /* check if p and p+6 are both prime */
        if (is_prime_u64(p) && is_prime_u64(p + 6))
        {
            count_pairs++;
            if (count_pairs == n)           /* n-th sexy pair found */
            {
                seq_t primes_between = 0;
                if (is_prime_u64(p + 1)) primes_between++;
                if (is_prime_u64(p + 2)) primes_between++;
                if (is_prime_u64(p + 3)) primes_between++;
                if (is_prime_u64(p + 4)) primes_between++;
                if (is_prime_u64(p + 5)) primes_between++;
                return primes_between;
            }
        }
        p++;                                 /* next candidate for first prime */
    }
}
