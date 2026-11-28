/*
 * A024676  a(n) is the number of prime divisors (counted by multiplicity) of
 *          A024675(n).
 * https://oeis.org/A024676
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001222(A024675(n)), where A024675(n) =
 *            (prime(n+1)+prime(n+2))/2
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/sieve_first_n_primes.h"

static uint32_t *A024676_primes = NULL;
static size_t A024676_count = 0;

static uint64_t A024676_avg(idx_t n)
{
    if (A024676_primes == NULL || (size_t)(n + 2) > A024676_count) {
        size_t cnt = 0;
        uint32_t *pr = NULL;
        sieve_first_n_primes(n + 2, &pr, &cnt);
        free(A024676_primes);
        A024676_primes = pr;
        A024676_count = cnt;
    }
    uint64_t p1 = A024676_primes[(size_t)n];
    uint64_t p2 = A024676_primes[(size_t)n + 1];
    return (p1 + p2) / 2;
}

seq_t a(idx_t n)
{
    uint64_t t = A024676_avg(n);
    unsigned count = 0;
    while (t % 2 == 0) {
        count++;
        t /= 2;
    }
    for (uint64_t i = 3; i <= t / i; i += 2) {
        while (t % i == 0) {
            count++;
            t /= i;
        }
    }
    if (t > 1)
        count++;
    return (seq_t)count;
}
