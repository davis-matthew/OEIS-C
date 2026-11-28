/*
 * A162775  a(n) = A141042(n+1)/2.
 * https://oeis.org/A162775
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A141042(n+1)/2 = (n+1)*(prime(n+2)-prime(n+1))/2
 * Range:     u8 n <= 44, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/sieve_first_n_primes.h"

static uint32_t *A162775_primes = NULL;
static size_t    A162775_cnt = 0;

static void
A162775_ensure(size_t needed)
{
    if (A162775_cnt >= needed)
        return;
    if (A162775_primes) {
        free(A162775_primes);
        A162775_primes = NULL;
        A162775_cnt = 0;
    }
    sieve_first_n_primes((idx_t)needed, &A162775_primes, &A162775_cnt);
}

seq_t
a(idx_t n)
{
    if (n < 1)
        return 0;
    A162775_ensure((size_t)n + 2);
    seq_t p1 = (seq_t)A162775_primes[n];      /* prime(n+1) */
    seq_t p2 = (seq_t)A162775_primes[n + 1];  /* prime(n+2) */
    seq_t gap = (p2 - p1) / 2;                /* gap between odd primes is even */
    return ((seq_t)n + 1) * gap;
}
