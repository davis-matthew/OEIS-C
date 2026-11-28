/*
 * A205372  Least s(k) such that n divides s(k)-s(j) for some j<k, where
 *          s=A024675.
 * https://oeis.org/A205372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least s(k) with n | s(k)-s(j) for some j<k,
 *            s(k)=A024675(k)=(prime(k+1)+prime(k+2))/2; found by scanning
 *            residues mod n (pigeonhole: k <= n+1)
 * Range:     u8 n <= 126, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   sieve_first_n_primes
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/sieve_first_n_primes.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint32_t *pr = NULL;
    size_t cnt = 0;
    sieve_first_n_primes(n + 3, &pr, &cnt);

    unsigned char *seen = (unsigned char *)calloc((size_t)n, 1);
    if (!seen) abort();

    uint64_t result = 0;
    for (size_t k = 1; k <= (size_t)n + 1; ++k) {
        uint64_t s = ((uint64_t)pr[k] + (uint64_t)pr[k + 1]) / 2;
        size_t r = (size_t)(s % (uint64_t)n);
        if (seen[r]) { result = s; break; }
        seen[r] = 1;
    }
    free(seen);
    free(pr);
    return (seq_t)result;
}
