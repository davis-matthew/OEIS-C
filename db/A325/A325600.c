/*
 * A325600  Positions of 1 in A325599.
 * https://oeis.org/A325600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A325599, where A325599(k) =
 *            A325597(k+1) - A325597(k); computed by search: A325597(n) =
 *            least number not of the form 2*A325597(m)+A325597(m-1), m < n
 * Range:     u8 n <= 68, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *pos = NULL;
    static size_t pos_cap = 0, pos_len = 0;
    static bool *blocked = NULL;
    static size_t blocked_cap = 0;
    static seq_t cand = 1, last = 0;
    static size_t cnt = 0;

    if (!pos) {
        pos_cap = 16;
        pos = mem_new(seq_t, pos_cap + 1);
        if (!pos) abort();
    }
    if (!blocked) {
        blocked_cap = 16;
        blocked = (bool *)calloc(blocked_cap + 1, sizeof(bool));
        if (!blocked) abort();
    }

    while (pos_len < (size_t)n) {
        while (true) {
            size_t ci = (size_t)cand;
            if (ci > blocked_cap) break;
            if (!blocked[ci]) break;
            ++cand;
        }
        seq_t v = cand;
        ++cnt;
        if (cnt >= 2) {
            seq_t forbid = 2 * v + last;
            size_t fi = (size_t)forbid;
            if (fi > blocked_cap) {
                size_t new_cap = blocked_cap;
                while (new_cap < fi) new_cap <<= 1;
                bool *tmp = (bool *)realloc(blocked, (new_cap + 1) * sizeof(bool));
                if (!tmp) abort();
                memset(tmp + blocked_cap + 1, 0, (new_cap - blocked_cap) * sizeof(bool));
                blocked = tmp;
                blocked_cap = new_cap;
            }
            blocked[fi] = true;

            if (v - last == 1) {
                if (pos_len + 1 > pos_cap) {
                    size_t new_cap = pos_cap * 2;
                    seq_t *tmp = mem_resize(seq_t, pos, new_cap + 1);
                    if (!tmp) abort();
                    pos = tmp;
                    pos_cap = new_cap;
                }
                ++pos_len;
                pos[pos_len] = (seq_t)(cnt - 1);
            }
        }
        last = v;
        ++cand;
    }
    return pos[(size_t)n];
}
