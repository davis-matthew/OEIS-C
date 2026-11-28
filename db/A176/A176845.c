/*
 * A176845  Numbers k such that A147846(k) + A147846(k+1) is a square.
 * https://oeis.org/A176845
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th k such that A147846(k)+A147846(k+1) is a
 *            square, where A147846(k) = m*(m+1)/2 for the k-th m with m or
 *            m+1 prime
 * Range:     u8 n <= 7, u16 n <= 26, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   is_prime, is_square, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime.h"
#include "../utils/is_square.h"
#include "../utils/mem.h"

static idx_t A176845_next_m(idx_t m)
{
    for (++m;; ++m) {
        if (is_prime(m) || is_prime(m + 1)) return m;
    }
}

seq_t a(idx_t n)
{
    static idx_t *found = NULL;
    static size_t cap = 0, len = 0;
    static idx_t k = 1;     /* current index in A147846 */
    static idx_t mk = 1;    /* m for index k */
    static idx_t mk1 = 0;   /* m for index k+1 (0 = not computed) */

    if (n == 0) return 0;
    while (len < n) {
        if (mk1 == 0) mk1 = A176845_next_m(mk);
        seq_t s = (seq_t)mk * ((seq_t)mk + 1) / 2
                + (seq_t)mk1 * ((seq_t)mk1 + 1) / 2;
        if (is_square(s)) {
            if (len == cap) {
                size_t nc = cap ? cap * 2 : 64;
                idx_t *t = mem_resize(idx_t, found, nc);
                if (!t) exit(EXIT_FAILURE);
                found = t;
                cap = nc;
            }
            found[len++] = k;
        }
        ++k;
        mk = mk1;
        mk1 = 0;
    }
    return (seq_t)found[n - 1];
}
