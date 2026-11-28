/*
 * A114257  Numbers n such that A014285(n) is prime.
 * https://oeis.org/A114257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th m such that A014285(m) = Sum_{j=1..m}
 *            j*prime(j) is prime
 * Range:     u8 n <= 25, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A114257_terms = NULL;
static size_t A114257_cnt = 0, A114257_cap = 0;
static uint64_t A114257_m = 0, A114257_sum = 0, A114257_p = 1;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A114257_cnt < (size_t)n) {
        /* advance to next prime */
        do { A114257_p++; } while (!is_prime_u64(A114257_p));
        A114257_m++;
        A114257_sum += A114257_m * A114257_p;
        if (is_prime_u64(A114257_sum)) {
            if (A114257_cnt == A114257_cap) {
                size_t nc = A114257_cap ? A114257_cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(A114257_terms, nc * sizeof(uint64_t));
                if (!t) return 0;
                A114257_terms = t;
                A114257_cap = nc;
            }
            A114257_terms[A114257_cnt++] = A114257_m;
        }
    }
    return (seq_t)A114257_terms[n - 1];
}
