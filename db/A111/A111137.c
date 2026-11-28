/*
 * A111137  Concatenation of digits of A056129(n), starting from the first 3,
 *          that form primes.
 * https://oeis.org/A111137
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th prime prefix of the digit string d(3)d(4)d(5)...,
 *            where d(k) = A056129(k) = prime(k)#/10 mod 10 (search: extend
 *            the prefix digit by digit and test primality)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static seq_t *A111137_terms = NULL;
static idx_t A111137_found = 0;
static idx_t A111137_cap = 0;
static bool A111137_init = false;
static seq_t A111137_v;
static unsigned A111137_prod;
static uint64_t A111137_p;

static void A111137_push(seq_t val)
{
    if (A111137_found >= A111137_cap) {
        idx_t nc = A111137_cap ? A111137_cap * 2 : 16;
        A111137_terms = mem_resize(seq_t, A111137_terms, (size_t)nc);
        A111137_cap = nc;
    }
    A111137_terms[A111137_found] = val;
    A111137_found++;
}

static uint64_t A111137_next_prime(uint64_t p)
{
    uint64_t c = p + 2;
    for (;; c += 2) {
        bool ok = true;
        for (uint64_t d = 3; d * d <= c; d += 2) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) return c;
    }
}

seq_t a(idx_t n)
{
    if (!A111137_init) {
        A111137_init = true;
        A111137_prod = 3;
        A111137_v = (seq_t)3;
        A111137_p = 5;
        if (is_prime_seq(A111137_v))
            A111137_push(A111137_v);
    }
    while (A111137_found < n) {
        A111137_p = A111137_next_prime(A111137_p);
        A111137_prod = (A111137_prod * (unsigned)(A111137_p % 10)) % 10;
        A111137_v = A111137_v * 10 + (seq_t)A111137_prod;
        if (is_prime_seq(A111137_v))
            A111137_push(A111137_v);
    }
    return A111137_terms[n - 1];
}
