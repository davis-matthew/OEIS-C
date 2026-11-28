/*
 * A166102  Odd numbers k such that A166100((k-1)/2)/k is not an integer.
 * https://oeis.org/A166102
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*b(n)^2, where b(n) is the n-th odd number with no prime
 *            factor == 1 (mod 6) (A166104); this is the conjecture a(n) =
 *            3*A166103(n). Computed by a sieve-like search with trial
 *            division
 * Range:     u8 n <= 4, u16 n <= 40, u32 n <= 92, u64 n <= 92, u128 n <= 92,
 *            big any n
 * Validated: full, pass, 92 terms through n = 92 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t *g_b = NULL;
static idx_t g_cnt = 0, g_cap = 0, g_next = 1;

static bool ok_b(idx_t m)
{
    for (idx_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            if (p % 6 == 1) return false;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1 && m % 6 == 1) return false;
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (g_cnt < n) {
        if (ok_b(g_next)) {
            if (g_cnt >= g_cap) {
                idx_t nc = g_cap ? g_cap * 2 : 64;
                idx_t *t = (idx_t *)realloc(g_b, (size_t)nc * sizeof(idx_t));
                if (!t) return (seq_t)0;
                g_b = t;
                g_cap = nc;
            }
            g_b[g_cnt++] = g_next;
        }
        g_next += 2;
    }
    seq_t r = (seq_t)g_b[n - 1];
    return (seq_t)3 * r * r;
}
