/*
 * A270532  Integers k such that A003266(p) is not divisible by p*(p+1)/2
 *          where p is the k-th prime.
 * https://oeis.org/A270532
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that prime(k) is the n-th term of A000057 (primes
 *            p whose Fibonacci rank of apparition is p+1); computed by sieve
 *            + test, counting prime indices
 * Range:     u8 n <= 53, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t b57_fibmod(uint64_t k, uint64_t p)
{
    uint64_t a = 0, b = 1;
    int i;
    for (i = 63; i >= 0; i--) {
        uint64_t c = a * ((2 * b + p - a) % p) % p;
        uint64_t d = (a * a + b * b) % p;
        if ((k >> i) & 1) {
            a = d;
            b = (c + d) % p;
        } else {
            a = c;
            b = d;
        }
    }
    return a;
}

static bool b57_ok(uint64_t p)
{
    uint64_t m, r, q;
    if (p == 2 || p == 3) return true;
    if (p % 5 != 2 && p % 5 != 3) return false;
    m = p + 1;
    r = m;
    for (q = 2; q * q <= r; q++) {
        if (r % q == 0) {
            if (b57_fibmod(m / q, p) == 0) return false;
            while (r % q == 0) r /= q;
        }
    }
    if (r > 1 && b57_fibmod(m / r, p) == 0) return false;
    return true;
}

static uint64_t *b57_terms = NULL;
static size_t b57_cnt = 0, b57_cap = 0;
static uint64_t b57_lim = 0;
static uint64_t b57_pc = 0;

static void b57_push(uint64_t v)
{
    if (b57_cnt == b57_cap) {
        b57_cap = b57_cap ? b57_cap * 2 : 1024;
        b57_terms = (uint64_t *)realloc(b57_terms, b57_cap * sizeof(uint64_t));
    }
    b57_terms[b57_cnt++] = v;
}

static void b57_extend(void)
{
    uint64_t newlim = b57_lim ? b57_lim * 2 : 4096;
    unsigned char *comp = (unsigned char *)malloc((size_t)newlim + 1);
    uint64_t i, j;
    memset(comp, 0, (size_t)newlim + 1);
    for (i = 2; i * i <= newlim; i++)
        if (!comp[i])
            for (j = i * i; j <= newlim; j += i) comp[j] = 1;
    for (i = (b57_lim < 2 ? 2 : b57_lim + 1); i <= newlim; i++)
        if (!comp[i]) {
            b57_pc++;
            if (b57_ok(i)) b57_push(b57_pc);
        }
    free(comp);
    b57_lim = newlim;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (b57_cnt < n) b57_extend();
    return (seq_t)b57_terms[n - 1];
}
