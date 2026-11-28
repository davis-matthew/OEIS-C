/*
 * A131072  Numbers m such that A081211(m) <> A081213(m).
 * https://oeis.org/A131072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m such that A081210(A081210(m)) <> fixed point of
 *            iterating A081210 from m; found by a linear search over m, with
 *            found terms cached
 * Range:     u8 n <= 1, u16 n <= 43, u32 n <= 43, u64 n <= 43, u128 n <= 43,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 43 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A131072_sqfree(uint64_t n)
{
    for (uint64_t d = 2; d * d <= n; ++d) {
        if (n % (d * d) == 0) return false;
    }
    return true;
}

/* A081210: multiplicative, a(p^e) = greatest squarefree <= p^e */
static uint64_t A131072_step(uint64_t n)
{
    if (n <= 1) return n;
    uint64_t res = 1, m = n;
    for (uint64_t p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            uint64_t e = 0, pe = 1;
            while (m % p == 0) {
                m /= p;
                e++;
                pe *= p;
            }
            if (e == 1) {
                res *= p;
            } else {
                uint64_t k = pe;
                while (!A131072_sqfree(k)) --k;
                res *= k;
            }
        }
    }
    if (m > 1) res *= m;
    return res;
}

static bool A131072_differs(uint64_t m)
{
    uint64_t x = A131072_step(A131072_step(m));
    uint64_t y = m;
    for (;;) {
        uint64_t z = A131072_step(y);
        if (z == y) break;
        y = z;
    }
    return x != y;
}

static uint64_t *A131072_terms = NULL;
static size_t A131072_cnt = 0, A131072_cap = 0;
static uint64_t A131072_next = 1;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (A131072_cnt < (size_t)n) {
        uint64_t m = A131072_next++;
        if (A131072_differs(m)) {
            if (A131072_cnt == A131072_cap) {
                A131072_cap = A131072_cap ? A131072_cap * 2 : 256;
                A131072_terms = (uint64_t *)realloc(A131072_terms, A131072_cap * sizeof(uint64_t));
            }
            A131072_terms[A131072_cnt++] = m;
        }
    }
    return (seq_t)A131072_terms[(size_t)n - 1];
}
