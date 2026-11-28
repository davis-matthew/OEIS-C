/*
 * A325524  Difference sequence of A325431.
 * https://oeis.org/A325524
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A325431(n+1) - A325431(n), where A325431 lists the k >= 1
 *            with v_3(k) == floor(v_2(k)/2) (mod 2); computed by incremental
 *            search with a cached list
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

static bool A325431_ok(idx_t k)
{
    unsigned e3 = 0, e2 = 0;
    while (k % 3 == 0) { e3++; k /= 3; }
    while (k % 2 == 0) { e2++; k /= 2; }
    return (e3 & 1u) == ((e2 >> 1) & 1u);
}

static idx_t *A325524_terms = NULL;
static size_t A325524_len = 0, A325524_cap = 0;
static idx_t A325524_next = 1;

static void A325524_fill(size_t m)
{
    while (A325524_len < m) {
        idx_t c = A325524_next;
        while (!A325431_ok(c)) c++;
        if (A325524_len == A325524_cap) {
            size_t nc = A325524_cap ? A325524_cap * 2 : 64;
            idx_t *p = (idx_t *)realloc(A325524_terms, nc * sizeof(idx_t));
            if (!p) abort();
            A325524_terms = p;
            A325524_cap = nc;
        }
        A325524_terms[A325524_len++] = c;
        A325524_next = c + 1;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    A325524_fill((size_t)n + 1);
    return (seq_t)(A325524_terms[n] - A325524_terms[n - 1]);
}
