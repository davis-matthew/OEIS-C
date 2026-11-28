/*
 * A127490  Primes in A127489.
 * https://oeis.org/A127490
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   search: a(n) = n-th prime among A127489(k) = Sum_{i=0..4}
 *            Prod_{j=0..4, j<>i} prime(k+j), k = 1, 2, 3,
 * Range:     u8 none, u16 n <= 1, u32 n <= 6, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   is_prime_seq, mem, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"
#include "../utils/next_prime.h"

static seq_t *A127490_terms = NULL;
static size_t A127490_cnt = 0, A127490_cap = 0;
static uint64_t A127490_w[5];
static bool A127490_init = false;

/* A127489 value of the current window: sum of products of four of the
   five primes (avoids forming the full five-fold product). */
static seq_t A127490_val(void)
{
    seq_t sum = 0;
    for (int i = 0; i < 5; ++i) {
        seq_t p = 1;
        for (int j = 0; j < 5; ++j)
            if (j != i) p *= (seq_t)A127490_w[j];
        sum += p;
    }
    return sum;
}

seq_t a(idx_t n)
{
    if (!A127490_init) {
        A127490_w[0] = 2;
        for (int i = 1; i < 5; ++i) A127490_w[i] = next_prime(A127490_w[i - 1]);
        A127490_cap = 64;
        A127490_terms = mem_new(seq_t, A127490_cap);
        A127490_cnt = 0;
        A127490_init = true;
    }
    while (A127490_cnt < (size_t)n) {
        seq_t v = A127490_val();
        if (is_prime_seq(v)) {
            if (A127490_cnt == A127490_cap) {
                A127490_cap *= 2;
                A127490_terms = mem_resize(seq_t, A127490_terms, A127490_cap);
            }
            A127490_terms[A127490_cnt++] = v;
        }
        for (int i = 0; i < 4; ++i) A127490_w[i] = A127490_w[i + 1];
        A127490_w[4] = next_prime(A127490_w[3]);
    }
    return A127490_terms[(size_t)n - 1];
}
