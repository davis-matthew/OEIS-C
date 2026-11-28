/*
 * A192489  Numbers m such that A099427(m) = 2.
 * https://oeis.org/A192489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search; b(1)=1, b(k)=1+gcd(k,b(k-1)) (A099427); a(n) = n-th m
 *            with b(m) = 2
 * Range:     u8 n <= 82, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *A192489_terms = NULL;
static size_t A192489_cnt = 0;
static size_t A192489_cap = 0;
static uint64_t A192489_m = 1;
static uint64_t A192489_prev = 1;

static uint64_t A192489_gcd(uint64_t x, uint64_t y)
{
    while (y) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    while (A192489_cnt < (size_t)n) {
        A192489_m++;
        A192489_prev = A192489_gcd(A192489_m, A192489_prev) + 1;
        if (A192489_prev == 2) {
            if (A192489_cnt == A192489_cap) {
                size_t nc = A192489_cap ? A192489_cap * 2 : 1024;
                uint64_t *t = (uint64_t *)realloc(A192489_terms, nc * sizeof(uint64_t));
                if (!t)
                    return (seq_t)0;
                A192489_terms = t;
                A192489_cap = nc;
            }
            A192489_terms[A192489_cnt++] = A192489_m;
        }
    }
    return (seq_t)A192489_terms[n - 1];
}
