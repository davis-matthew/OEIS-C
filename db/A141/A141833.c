/*
 * A141833  Integers n>1 such that A141822(n)=3.
 * https://oeis.org/A141833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer m>1 with A141822(m)=3; found by search
 *            (exists coprime k<m with all partial quotients of m/k <= 3, but
 *            none with all <= 2)
 * Range:     u8 n <= 128, u16 n <= 5563, u32 n <= 5563, u64 n <= 5563,
 *            u128 n <= 5563, big any n
 * Validated: full, pass, 5563 terms through n = 5563 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A141833_is_term(idx_t m)
{
    bool found3 = false;
    for (idx_t k = m / 4 + 1; k < m; ++k) {
        idx_t x = m, y = k;
        idx_t mx = 0;
        while (y) {
            idx_t q = x / y;
            if (q > 3) { mx = 4; break; }
            if (q > mx) mx = q;
            idx_t r = x % y;
            x = y;
            y = r;
        }
        /* x is gcd now */
        if (x != 1 || mx > 3 || mx == 0) continue;
        if (mx <= 2) return false;
        found3 = true;
    }
    return found3;
}

static idx_t *A141833_cache = NULL;
static idx_t A141833_len = 0;
static size_t A141833_cap = 0;
static idx_t A141833_next = 2;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A141833_len < n) {
        while (!A141833_is_term(A141833_next)) ++A141833_next;
        if ((size_t)A141833_len == A141833_cap) {
            size_t nc = A141833_cap ? A141833_cap * 2 : 64;
            idx_t *t = (idx_t *)realloc(A141833_cache, nc * sizeof(idx_t));
            if (!t) return (seq_t)0;
            A141833_cache = t;
            A141833_cap = nc;
        }
        A141833_cache[A141833_len++] = A141833_next;
        ++A141833_next;
    }
    return (seq_t)A141833_cache[n - 1];
}
