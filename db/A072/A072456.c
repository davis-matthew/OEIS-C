/*
 * A072456  Annihilating primes for A000522.
 * https://oeis.org/A072456
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   primes p such that no k in 0..p-1 has A000522(k) == 0 (mod p),
 *            where A000522(0)=1, A000522(k)=k*A000522(k-1)+1; computed by a
 *            search with memoization
 * Range:     u8 n <= 20, u16 n <= 2434, u32 n <= 3000, u64 n <= 3000,
 *            u128 n <= 3000, big any n
 * Validated: full, pass, 3000 terms through n = 3000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A072456_terms = 0;
static uint64_t A072456_cnt = 0, A072456_cap = 0;
static uint64_t A072456_next = 2;

static int A072456_isprime(uint64_t x) {
    if (x < 2) return 0;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static int A072456_annihilating(uint64_t p) {
    uint64_t r = 1 % p;
    if (r == 0) return 0;
    for (uint64_t k = 1; k < p; k++) {
        r = (k * r + 1) % p;
        if (r == 0) return 0;
    }
    return 1;
}

seq_t a(idx_t n) {
    while (A072456_cnt < (uint64_t)n) {
        uint64_t p = A072456_next++;
        if (!A072456_isprime(p)) continue;
        if (!A072456_annihilating(p)) continue;
        if (A072456_cnt == A072456_cap) {
            A072456_cap = A072456_cap ? A072456_cap * 2 : 1024;
            A072456_terms = (uint64_t *)realloc(A072456_terms, A072456_cap * sizeof(uint64_t));
        }
        A072456_terms[A072456_cnt++] = p;
    }
    return (seq_t)A072456_terms[n - 1];
}
