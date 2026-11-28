/*
 * A260594  a(n) is the least k such that A260590(k) = A260593(n).
 * https://oeis.org/A260594
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = least k with A260590(k) = A260593(n); computed by
 *            scanning k = 1, 2, ... and recording k at each first appearance
 *            of a new drop time
 * Range:     u8 n <= 4, u16 n <= 30, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static seq_t A260594_drop(idx_t n)
{
    seq_t start = (seq_t)2 * (seq_t)n + 1;
    seq_t orig = start;
    seq_t steps = 0;
    while (start >= orig) {
        if ((start & 1) == 0) start >>= 1;
        else start = (start * 3 + 1) >> 1;
        ++steps;
    }
    return steps;
}

seq_t a(idx_t n)
{
    static idx_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static unsigned char *seen = NULL;
    static size_t seen_cap = 0;
    static idx_t next_k = 1;

    if (n < 1) return 0;
    if (cap == 0) {
        cap = 64;
        terms = (idx_t *)malloc(cap * sizeof(idx_t));
        if (!terms) { cap = 0; return 0; }
    }
    if (seen_cap == 0) {
        seen_cap = 1024;
        seen = (unsigned char *)malloc(seen_cap);
        if (!seen) { seen_cap = 0; return 0; }
        memset(seen, 0, seen_cap);
    }
    while (cnt < (size_t)n) {
        idx_t k = next_k++;
        seq_t d = A260594_drop(k);
        size_t dl = (size_t)(long long)d;
        if (dl >= seen_cap) {
            size_t nc = seen_cap * 2;
            while (nc <= dl) nc *= 2;
            unsigned char *t = (unsigned char *)realloc(seen, nc);
            if (!t) return 0;
            memset(t + seen_cap, 0, nc - seen_cap);
            seen = t;
            seen_cap = nc;
        }
        if (!seen[dl]) {
            seen[dl] = 1;
            if (cnt == cap) {
                size_t nc = cap * 2;
                idx_t *t = (idx_t *)realloc(terms, nc * sizeof(idx_t));
                if (!t) return 0;
                terms = t;
                cap = nc;
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[(size_t)n - 1];
}
