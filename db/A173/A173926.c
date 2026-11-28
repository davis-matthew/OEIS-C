/*
 * A173926  First differences of A054270.
 * https://oeis.org/A173926
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A054270(n+1) - A054270(n), where A054270(k) = largest
 *            prime < prime(k)^2 (found by downward primality search)
 * Range:     u8 n <= 8, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   is_prime, sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/is_prime.h"
#include "../utils/sieve_first_n_primes.h"

static uint32_t *A173926_primes = NULL;
static size_t A173926_cnt = 0;

static void A173926_ensure(idx_t needed)
{
    if (A173926_cnt >= needed)
        return;
    if (A173926_primes)
        free(A173926_primes);
    A173926_primes = NULL;
    A173926_cnt = 0;
    idx_t want = needed < 64 ? 64 : needed * 2;
    sieve_first_n_primes(want, &A173926_primes, &A173926_cnt);
}

/* A054270(k): largest prime strictly below prime(k)^2 */
static uint64_t A054270_a(idx_t k)
{
    uint64_t p = (uint64_t)A173926_primes[k - 1];
    uint64_t c = p * p - 1;
    if (c > 2 && (c & 1) == 0)
        c--;
    while (!is_prime((idx_t)c)) {
        if (c <= 3) {
            c = 2;
            break;
        }
        c -= 2;
    }
    return c;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    A173926_ensure(n + 1);
    uint64_t lo = A054270_a(n);
    uint64_t hi = A054270_a(n + 1);
    return (seq_t)(hi - lo);
}
