/*
 * A115655  Both n and the reverse of n are brilliant numbers (A078972).
 * https://oeis.org/A115655
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th number m such that both m and reverse(m) are
 *            brilliant numbers (A078972); computed by search with trial
 *            division
 * Range:     u8 n <= 4, u16 n <= 27, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int pr_ndig(seq_t x)
{
    int c = 0;
    while (x > 0) { x /= 10; c++; }
    return c;
}

static bool pr_isprime(seq_t x)
{
    if (x < 2) return false;
    for (seq_t d = 2; d * d <= x; d++)
        if (x % d == 0) return false;
    return true;
}

static bool pr_brilliant(seq_t m)
{
    if (m < 4) return false;
    seq_t p = 0;
    for (seq_t d = 2; d * d <= m; d++) {
        if (m % d == 0) { p = d; break; }
    }
    if (p == 0) return false;
    seq_t q = m / p;
    if (!pr_isprime(q)) return false;
    return pr_ndig(p) == pr_ndig(q);
}

static seq_t pr_reverse(seq_t x)
{
    seq_t r = 0;
    while (x > 0) { r = r * 10 + x % 10; x /= 10; }
    return r;
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t size = 0, cap = 0;
    static seq_t m = 3;

    if (n < 1) return (seq_t)0;
    while (size < (size_t)n) {
        ++m;
        if (pr_brilliant(m) && pr_brilliant(pr_reverse(m))) {
            if (size == cap) {
                size_t nc = cap ? cap * 2 : 64;
                seq_t *t = mem_resize(seq_t, cache, nc);
                if (!t) abort();
                cache = t;
                cap = nc;
            }
            cache[size++] = m;
        }
    }
    return cache[n - 1];
}
