/*
 * A106759  Primes with digit sum = 19.
 * https://oeis.org/A106759
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   not stated
 * Range:     u8 n <= 1, u16 n <= 605, u32 n <= 3833, u64 n <= 3857,
 *            u128 n <= 3851, big n <= 3807
 * Validated: full, timeout, 3807 terms through n = 3807 (2026-11-20)
 * Helpers:   digit_sum_u64, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* This function finds the n-th prime whose digit sum is 19 by brute‑force search. */
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/digit_sum_u64.h"
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    uint64_t p   = 199;   /* first prime with digit sum 19 */
    idx_t    cnt = 0;     /* how many such primes found so far */

    for (;; p += 2)       /* iterate over odd numbers only */
    {
        if (is_prime_u64(p) && digit_sum_u64(p) == 19U)
        {
            ++cnt;
            if (cnt == n)
                return (seq_t)p;
        }
    }
}
