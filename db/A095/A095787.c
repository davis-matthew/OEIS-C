/*
 * A095787  Numbers n such that A095163(n) is different from A033677(n).
 * https://oeis.org/A095787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m with A095163(m) != A033677(m); computed by
 *            incremental search over m
 * Range:     u8 n <= 43, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t *s_cnt = NULL;
static size_t s_cnt_cap = 0;
static idx_t *s_found = NULL;
static size_t s_found_len = 0, s_found_cap = 0;
static idx_t s_cur = 0;

static void s_ensure_cnt(size_t need)
{
    if (need < s_cnt_cap) return;
    size_t nc = s_cnt_cap ? s_cnt_cap : 1024;
    while (nc <= need) nc <<= 1;
    idx_t *p = (idx_t *)realloc(s_cnt, nc * sizeof(idx_t));
    for (size_t i = s_cnt_cap; i < nc; ++i) p[i] = 0;
    s_cnt = p;
    s_cnt_cap = nc;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (s_found_len < (size_t)n) {
        idx_t m = ++s_cur;
        s_ensure_cnt((size_t)m);
        idx_t best = m;
        idx_t lastd = 1;
        for (idx_t d = 1; d * d <= m; ++d) {
            if (m % d == 0) {
                lastd = d;
                idx_t o = m / d;
                if (d < best && s_cnt[d] < d) best = d;
                if (o < best && s_cnt[o] < o) best = o;
            }
        }
        s_cnt[best]++;
        idx_t b = m / lastd; /* A033677(m) */
        if (b != best) {
            if (s_found_len == s_found_cap) {
                size_t nc = s_found_cap ? s_found_cap * 2 : 256;
                s_found = (idx_t *)realloc(s_found, nc * sizeof(idx_t));
                s_found_cap = nc;
            }
            s_found[s_found_len++] = m;
        }
    }
    return (seq_t)s_found[n - 1];
}
