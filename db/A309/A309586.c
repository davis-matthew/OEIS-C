/*
 * A309586  Primes p with 1 zero in a fundamental period of A006190 mod p.
 * https://oeis.org/A309586
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   primes p whose A006190 mod p has exactly 1 zero per period, i.e.
 *            with alpha the first n>0 where A006190(n) == 0 (mod p),
 *            A006190(alpha+1) == 1 (mod p); found by search over primes
 * Range:     u8 n <= 19, u16 n <= 1200, u32 n <= 1200, u64 n <= 1200,
 *            u128 n <= 1200, big any n
 * Validated: full, pass, 1200 terms through n = 1200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A309586_terms = 0;
static size_t A309586_cnt = 0, A309586_cap = 0;
static uint64_t A309586_next = 2;

static int A309586_isprime(uint64_t n) {
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;
    for (uint64_t d = 3; d * d <= n; d += 2)
        if (n % d == 0) return 0;
    return 1;
}

static int A309586_good(uint64_t p) {
    uint64_t x = 1, y = 3 % p;
    while (x != 0) {
        uint64_t nx = y;
        uint64_t ny = (3 * y + x) % p;
        x = nx;
        y = ny;
    }
    return y == 1;
}

seq_t a(idx_t n) {
    while (A309586_cnt < (size_t)n) {
        uint64_t p = A309586_next++;
        if (!A309586_isprime(p)) continue;
        if (!A309586_good(p)) continue;
        if (A309586_cnt == A309586_cap) {
            A309586_cap = A309586_cap ? A309586_cap * 2 : 256;
            A309586_terms = (uint64_t *)realloc(A309586_terms, A309586_cap * sizeof(uint64_t));
        }
        A309586_terms[A309586_cnt++] = p;
    }
    return (seq_t)A309586_terms[n - 1];
}
