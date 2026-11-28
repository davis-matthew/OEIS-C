/*
 * A097435  Numbers n such that n and its reversal are distinct brilliant
 *          numbers (A078972).
 * https://oeis.org/A097435
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th number m such that m and its digit reversal are
 *            distinct brilliant numbers (A078972); computed by search with
 *            trial division
 * Range:     u8 none, u16 n <= 16, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static int A097435_ndig(seq_t x)
{
    int c = 0;
    while (x > 0) { c++; x /= 10; }
    return c;
}

static bool A097435_isbril(seq_t x)
{
    if (x < 4) return false;
    seq_t p;
    for (p = 2; p <= x / p; ++p) {
        if (x % p == 0) break;
    }
    if (p > x / p) return false;          /* x is prime */
    seq_t q = x / p;
    /* q must be prime */
    for (seq_t d = 2; d <= q / d; ++d) {
        if (q % d == 0) return false;
    }
    return A097435_ndig(p) == A097435_ndig(q);
}

static seq_t A097435_rev(seq_t x)
{
    seq_t r = 0;
    while (x > 0) { r = r * 10 + x % 10; x /= 10; }
    return r;
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t cnt = 0, cap = 0;
    static seq_t next = 143;
    static bool done = false;

    if (n < 1) return (seq_t)0;
    while (cnt < (size_t)n) {
        if (done) return (seq_t)0;
        seq_t m = next;
        if (A097435_isbril(m)) {
            seq_t r = A097435_rev(m);
            if (r != m && A097435_isbril(r)) {
                if (cnt == cap) {
                    size_t nc = cap ? cap * 2 : 64;
                    seq_t *t = mem_resize(seq_t, cache, nc);
                    if (!t) abort();
                    cache = t;
                    cap = nc;
                }
                cache[cnt++] = m;
            }
        }
        ++next;
        if (next == 0) done = true;       /* wrapped around in a small seq_t */
    }
    return cache[n - 1];
}
