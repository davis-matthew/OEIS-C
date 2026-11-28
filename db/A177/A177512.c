/*
 * A177512  A053735-deficient numbers.
 * https://oeis.org/A177512
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th m >= 1 with sum_{d|m, d<m} A053735(d) < A053735(m);
 *            found by incremental search with cached terms
 * Range:     u8 n <= 58, u16 n <= 8403, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static idx_t A177512_ds3(idx_t x)
{
    idx_t s = 0;
    for (; x != 0; x /= 3)
        s += x % 3;
    return s;
}

static int A177512_test(idx_t m)
{
    idx_t sum = 0;
    for (idx_t i = 1; i * i <= m; i++) {
        if (m % i == 0) {
            idx_t j = m / i;
            if (i < m)
                sum += A177512_ds3(i);
            if (j != i && j < m)
                sum += A177512_ds3(j);
        }
    }
    return sum < A177512_ds3(m);
}

static idx_t *A177512_terms = 0;
static size_t A177512_cnt = 0, A177512_cap = 0;
static idx_t A177512_next = 1;

seq_t a(idx_t n)
{
    while (A177512_cnt < (size_t)n) {
        if (A177512_test(A177512_next)) {
            if (A177512_cnt == A177512_cap) {
                A177512_cap = A177512_cap ? A177512_cap * 2 : 1024;
                A177512_terms = (idx_t *)realloc(A177512_terms, A177512_cap * sizeof(idx_t));
            }
            A177512_terms[A177512_cnt++] = A177512_next;
        }
        A177512_next++;
    }
    return (seq_t)A177512_terms[n - 1];
}
