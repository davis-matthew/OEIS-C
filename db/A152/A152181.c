/*
 * A152181  Primes p such that q-p is a square, q=nextprime(p) and p and q are
 *          subsequent terms in A073609.
 * https://oeis.org/A152181
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A073609(A152180(n)); search: walk A073609 (a(0)=2, next =
 *            smallest prime x+k^2) and keep x when x+k^2 is also nextprime(x)
 * Range:     u8 n <= 2, u16 n <= 2, u32 n <= 27, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A152181_res = NULL;
static size_t A152181_cnt = 0, A152181_cap = 0;
static uint64_t A152181_x = 2;   /* current A073609 term */

static void A152181_push(uint64_t v)
{
    if (A152181_cnt == A152181_cap) {
        A152181_cap = A152181_cap ? A152181_cap * 2 : 64;
        A152181_res = (uint64_t *)realloc(A152181_res, A152181_cap * sizeof(uint64_t));
    }
    A152181_res[A152181_cnt++] = v;
}

static void A152181_step(void)
{
    uint64_t x = A152181_x, k = 1, y;
    for (;; k++) {
        y = x + k * k;
        if (is_prime_u64(y)) break;
    }
    /* check y is the next prime after x */
    bool nxt = true;
    uint64_t t = x + 1;
    uint64_t stp = 1;
    if (x > 2) {
        if ((t & 1) == 0) t++;
        stp = 2;
    }
    for (; t < y; t += stp) {
        if (is_prime_u64(t)) { nxt = false; break; }
    }
    if (nxt) A152181_push(x);
    A152181_x = y;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A152181_cnt < (size_t)n) A152181_step();
    return (seq_t)A152181_res[n - 1];
}
