/*
 * A165461  Positions of zeros in A165460.
 * https://oeis.org/A165461
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search over k >= 0 for zeros of A165460(k) = Sum_{i=0..4k+2}
 *            J(i,12k+7). With m = 12k+7 = f*s^2, where f is the product of
 *            the primes with odd exponent, Polya's formula gives A165460(k) =
 *            S_f * Product_{p | s, p not dividing f} (1 - J(p,f)), where S_f
 *            = Sum_{i<f/3} J(i,f) > 0 (because L(1,chi) >...
 * Range:     u8 n <= 8, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static int A165461_jacobi(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return (n == 1) ? 1 : 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t r = n & 7;
            if (r == 3 || r == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

static bool A165461_zero(uint64_t k) {
    uint64_t m = 12 * k + 7;
    uint64_t rest = m, f = 1;
    uint64_t evp[32];
    int ne = 0;
    for (uint64_t p = 5; p * p <= rest; p += 2) {
        if (rest % p) continue;
        int e = 0;
        while (rest % p == 0) { rest /= p; e++; }
        if (e & 1) f *= p;
        else evp[ne++] = p;
    }
    if (rest > 1) f *= rest;
    if (ne == 0) return false;
    for (int i = 0; i < ne; i++)
        if (A165461_jacobi(evp[i], f) == 1) return true;
    return false;
}

static uint64_t *A165461_found = 0;
static size_t A165461_cnt = 0, A165461_cap = 0;
static uint64_t A165461_next = 0;

seq_t a(idx_t n)
{
    while (A165461_cnt <= (size_t)n) {
        uint64_t k = A165461_next++;
        if (A165461_zero(k)) {
            if (A165461_cnt == A165461_cap) {
                A165461_cap = A165461_cap ? A165461_cap * 2 : 256;
                A165461_found = (uint64_t *)realloc(A165461_found, A165461_cap * sizeof(uint64_t));
            }
            A165461_found[A165461_cnt++] = k;
        }
    }
    return (seq_t)A165461_found[n];
}
