/*
 * A256489  First differences of A257509: a(n) = A257509(n+1) - A257509(n).
 * https://oeis.org/A256489
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, hear
 * Formula:   a(n) = A257509(n+1) - A257509(n); A257509 found by search
 *            (binary beanstalk, nearest leaf descendant two edges away)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static int A257509_pop(uint64_t x)
{
    int c = 0;
    while (x) { c += (int)(x & 1U); x >>= 1; }
    return c;
}

static int A257509_kids(uint64_t m, uint64_t *out)
{
    int cnt = 0;
    uint64_t k;
    for (k = 1; k <= 64; k++) {
        uint64_t x = m + k;
        if ((uint64_t)A257509_pop(x) == k) out[cnt++] = x;
    }
    return cnt;
}

static int A257509_is_leaf(uint64_t m)
{
    uint64_t t[64];
    return A257509_kids(m, t) == 0;
}

static int A257509_test(uint64_t n)
{
    uint64_t ch[64], gc[64];
    int c = A257509_kids(n, ch);
    int i, j, g;
    if (c == 0) return 0;
    for (i = 0; i < c; i++)
        if (A257509_is_leaf(ch[i])) return 0;
    for (i = 0; i < c; i++) {
        g = A257509_kids(ch[i], gc);
        for (j = 0; j < g; j++)
            if (A257509_is_leaf(gc[j])) return 1;
    }
    return 0;
}

static uint64_t *A257509_terms = NULL;
static size_t A257509_len = 0, A257509_cap = 0;
static uint64_t A257509_next = 0;

static uint64_t A257509_a(uint64_t n)
{
    while (A257509_len < (size_t)n) {
        if (A257509_test(A257509_next)) {
            if (A257509_len == A257509_cap) {
                size_t nc = A257509_cap ? A257509_cap * 2 : 256;
                uint64_t *p = (uint64_t *)realloc(A257509_terms, nc * sizeof(uint64_t));
                if (!p) exit(1);
                A257509_terms = p;
                A257509_cap = nc;
            }
            A257509_terms[A257509_len++] = A257509_next;
        }
        A257509_next++;
    }
    return A257509_terms[(size_t)n - 1];
}

seq_t a(idx_t n)
{
    uint64_t hi = A257509_a((uint64_t)n + 1);
    uint64_t lo = A257509_a((uint64_t)n);
    return (seq_t)(hi - lo);
}
