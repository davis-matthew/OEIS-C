/*
 * A153013  Starting with input 0, find the binary value of the input. Then
 *          interpret resulting string of 1's and 0's as prime-based numbers,
 *          as follows: 0's are separators, uninterrupted strings of 1's are
 *          interpreted from right to left as exponents of the prime numbers.
 *          Output is returned as input for the...
 * https://oeis.org/A153013
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; for n >= 1, a(n) = A005940(1+a(n-1)), where
 *            A005940(1+m) = Product of prime(k)^(number of 1-bits of m
 *            followed by k-1 zeros)
 * Range:     u8 n <= 16, u16 n <= 17, u32 n <= 18, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: full, pass, 24 terms through n = 23 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define A153013_SIEVE_LIMIT 400000
#define A153013_MAXP 33000

static uint32_t A153013_primes[A153013_MAXP];
static size_t A153013_np = 0;

static void A153013_init(void) {
    if (A153013_np) return;
    static unsigned char comp[A153013_SIEVE_LIMIT + 1];
    for (uint32_t i = 2; i <= A153013_SIEVE_LIMIT; i++) {
        if (!comp[i]) {
            if (A153013_np < A153013_MAXP) A153013_primes[A153013_np++] = i;
            for (uint64_t j = (uint64_t)i * i; j <= A153013_SIEVE_LIMIT; j += i) comp[j] = 1;
        }
    }
}

static seq_t A153013_doudna(seq_t m) {
    seq_t result = 1;
    size_t i = 1;
    while (m > 0) {
        if (m % 2 == 1) {
            if (i <= A153013_np) result *= (seq_t)A153013_primes[i - 1];
            m = (m - 1) / 2;
        } else {
            m /= 2;
            i++;
        }
    }
    return result;
}

seq_t a(idx_t n) {
    A153013_init();
    seq_t x = 0;
    for (idx_t k = 0; k < n; k++) {
        x = A153013_doudna(x);
    }
    return x;
}
