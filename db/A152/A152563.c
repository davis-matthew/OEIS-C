/*
 * A152563  Primes in A152535.
 * https://oeis.org/A152563
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th prime among k*prime(k) - Sum_{i=1..k}
 *            prime(i), k = 1, 2, 3,
 * Range:     u8 n <= 6, u16 n <= 37, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   is_prime_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/next_prime.h"

static uint64_t *A152563_found = NULL;
static size_t A152563_cnt = 0, A152563_cap = 0;
static uint64_t A152563_k = 1, A152563_p = 2;
static uint64_t A152563_S = 2;

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while (A152563_cnt < (size_t)n) {
        /* A152535(k) = k*prime(k) - Sum_{i<=k} prime(i) */
        uint64_t t = A152563_k * A152563_p - A152563_S;
        if (is_prime_u64(t)) {
            if (A152563_cnt == A152563_cap) {
                size_t nc = A152563_cap ? A152563_cap * 2 : 64;
                uint64_t *nb = (uint64_t *)realloc(A152563_found, nc * sizeof(uint64_t));
                if (nb == NULL)
                    return (seq_t)0;
                A152563_found = nb;
                A152563_cap = nc;
            }
            A152563_found[A152563_cnt++] = t;
        }
        A152563_k++;
        A152563_p = next_prime(A152563_p);
        A152563_S += A152563_p;
    }
    return (seq_t)A152563_found[(size_t)n - 1];
}
