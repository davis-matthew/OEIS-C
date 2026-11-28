/*
 * A292203  Primes as they appear in A003188.
 * https://oeis.org/A292203
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime in order of appearance in A003188 (Gray code
 *            of k = k XOR floor(k/2)); computed by scanning k = 0,1,2,... and
 *            testing primality of gray(k)
 * Range:     u8 n <= 54, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
	uint64_t count = 0;
	uint64_t k = 0;
	for (;;) {
		uint64_t g = k ^ (k >> 1);
		if (g >= 2 && is_prime_u64(g)) {
			count++;
			if (count == (uint64_t)n)
				return (seq_t)g;
		}
		k++;
	}
}
