/*
 * A284492  Positions of 1 in A284490; complement of A284491.
 * https://oeis.org/A284492
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A284490, the fixed point of s^2
 *            (s: 0->1, 1->0011) starting with 1; computed by generating a
 *            prefix of the word and scanning it
 * Range:     u8 n <= 147, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static seq_t A284492_a(idx_t n);

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cap = (size_t)n * 3 + 20;
    for (;;) {
        /* build prefix of fixed point of sigma^2: 0->0011, 1->1100110011 */
        char *cur = (char *)malloc(cap + 16);
        char *nxt = (char *)malloc(cap + 16);
        size_t len = 1;
        cur[0] = 1;
        while (len < cap) {
            size_t m = 0;
            for (size_t i = 0; i < len && m < cap; ++i) {
                if (cur[i] == 0) {
                    nxt[m++] = 0; nxt[m++] = 0; nxt[m++] = 1; nxt[m++] = 1;
                } else {
                    nxt[m++] = 1; nxt[m++] = 1; nxt[m++] = 0; nxt[m++] = 0;
                    nxt[m++] = 1; nxt[m++] = 1; nxt[m++] = 0; nxt[m++] = 0;
                    nxt[m++] = 1; nxt[m++] = 1;
                }
            }
            char *t = cur; cur = nxt; nxt = t;
            len = m;
        }
        idx_t cnt = 0;
        size_t pos = 0;
        bool found = false;
        for (size_t i = 0; i < len; ++i) {
            if (cur[i] == 1) {
                ++cnt;
                if (cnt == n) { pos = i + 1; found = true; break; }
            }
        }
        free(cur);
        free(nxt);
        if (found) return (seq_t)pos;
        cap *= 2;
    }
}
