/*
 * A152010  Sum of digits of A127335(n).
 * https://oeis.org/A152010
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less, base
 * Formula:   a(n) = A007953(A127335(n)), where A127335(n) =
 *            prime(n)+...+prime(n+7); computed by sieve, then digit sum
 * Range:     u8 n <= 7, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../utils/sieve_first_n_primes.h"

static uint32_t *A127335_primes = NULL;
static idx_t A127335_cached = 0;

static void A127335_ensure(idx_t need_index)
{
    if (A127335_cached > need_index)
        return;
    idx_t count_needed = need_index + 1;
    uint32_t *tmp;
    size_t cnt;
    sieve_first_n_primes(count_needed, &tmp, &cnt);
    if (A127335_primes != NULL)
        free(A127335_primes);
    A127335_primes = tmp;
    A127335_cached = (idx_t)cnt;
}

static seq_t A127335_a(idx_t n)
{
    if (n < 1)
        return 0;
    idx_t last_index = n + 6;
    A127335_ensure(last_index);
    seq_t sum = 0;
    for (idx_t i = n - 1; i <= last_index; ++i)
        sum += (seq_t)A127335_primes[i];
    return sum;
}

static seq_t A007953_a(seq_t num)
{
    seq_t sum = 0;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

seq_t a(idx_t n)
{
    return A007953_a(A127335_a(n));
}
