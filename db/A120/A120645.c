/*
 * A120645  Numbers not in A121644.
 * https://oeis.org/A120645
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th positive integer not in A121644; computed by running
 *            the greedy search for A121644 (smallest term > previous with
 *            squarefree cumulative sum) and collecting every skipped integer
 * Range:     u8 n <= 12, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   is_squarefree, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_squarefree.h"

seq_t a(idx_t n)
{
    static seq_t *comp = NULL;
    static size_t cnt = 0, cap = 0;
    static seq_t prev = 0;
    static seq_t sum = 0;

    if (!comp) {
        cap = 64;
        comp = mem_new(seq_t, cap);
    }

    while (cnt < (size_t)n) {
        seq_t cand = prev + 1;
        /* find next term of A121644; every rejected candidate is a complement term */
        for (;;) {
            seq_t ns = sum + cand;
            if (is_squarefree(ns)) break;
            if (cnt >= cap) {
                size_t nc = cap * 2;
                seq_t *t = mem_resize(seq_t, comp, nc);
                if (!t) exit(EXIT_FAILURE);
                comp = t;
                cap = nc;
            }
            comp[cnt++] = cand;
            ++cand;
        }
        sum += cand;
        prev = cand;
    }
    return comp[(size_t)n - 1];
}
