/*
 * A357363  Primes p such that either p^(q-1) == 1 (mod q^2) or q^(p-1) == 1
 *          (mod p^2), where q = A151800(A151800(p)).
 * https://oeis.org/A357363
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hard, more
 * Formula:   a(n) = n-th prime p with q = prevprime(prevprime(p)) such that
 *            p^(q-1) == 1 (mod q^2) or q^(p-1) == 1 (mod p^2); computed by a
 *            memoized incremental search over primes
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 4, u64 n <= 4, u128 n <= 4,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t A357363_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    unsigned __int128 r = 1 % m, x = b % m;
    while (e) {
        if (e & 1) r = (r * x) % m;
        x = (x * x) % m;
        e >>= 1;
    }
    return (uint64_t)r;
}

static uint64_t *A357363_terms = 0;
static size_t A357363_cnt = 0, A357363_cap = 0;
static uint64_t A357363_cur = 3, A357363_r1 = 3, A357363_r2 = 2;

seq_t a(idx_t n)
{
    while (A357363_cnt < (size_t)n) {
        A357363_cur += 2;
        uint64_t p = A357363_cur;
        if (!is_prime_u64(p)) continue;
        uint64_t q = A357363_r2;
        bool ok = false;
        if (A357363_powmod(p, q - 1, q * q) == 1) ok = true;
        else if (A357363_powmod(q, p - 1, p * p) == 1) ok = true;
        A357363_r2 = A357363_r1;
        A357363_r1 = p;
        if (ok) {
            if (A357363_cnt == A357363_cap) {
                A357363_cap = A357363_cap ? A357363_cap * 2 : 64;
                A357363_terms = (uint64_t *)realloc(A357363_terms, A357363_cap * sizeof(uint64_t));
            }
            A357363_terms[A357363_cnt++] = p;
        }
    }
    return (seq_t)A357363_terms[(size_t)n - 1];
}
