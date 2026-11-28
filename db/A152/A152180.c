/*
 * A152180  Numbers n such that A073609(n+1)=nextprime(A073609(n)).
 * https://oeis.org/A152180
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index k >= 1 with A073609(k) =
 *            nextprime(A073609(k-1)), A073609(0)=2; computed by direct search
 * Range:     u8 n <= 4, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A152180_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((__uint128_t)a * b) % m);
}

static uint64_t A152180_powmod(uint64_t a, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    a %= m;
    while (e) {
        if (e & 1) r = A152180_mulmod(r, a, m);
        a = A152180_mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

static bool A152180_isprime(uint64_t n)
{
    static const uint64_t sm[] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (int i = 0; i < 12; ++i) {
        if (n == sm[i]) return true;
        if (n % sm[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i) {
        uint64_t x = A152180_powmod(sm[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = A152180_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t *A152180_terms = NULL;
static size_t A152180_cnt = 0, A152180_cap = 0;
static uint64_t A152180_cur = 2;
static uint64_t A152180_k = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (A152180_cnt < (size_t)n) {
        uint64_t prev = A152180_cur;
        uint64_t d = 1;
        while (!A152180_isprime(prev + d * d)) ++d;
        uint64_t cand = prev + d * d;
        uint64_t np = prev + 1;
        while (!A152180_isprime(np)) ++np;
        A152180_cur = cand;
        ++A152180_k;
        if (np == cand) {
            if (A152180_cnt == A152180_cap) {
                A152180_cap = A152180_cap ? A152180_cap * 2 : 64;
                A152180_terms = (uint64_t *)realloc(A152180_terms, A152180_cap * sizeof(uint64_t));
            }
            A152180_terms[A152180_cnt++] = A152180_k;
        }
    }
    return (seq_t)A152180_terms[n - 1];
}
