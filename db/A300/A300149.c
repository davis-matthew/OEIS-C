/*
 * A300149  Terms from A300148 that disappear, according to the "Erase or
 *          triple" protocol (see the Crossref section).
 * https://oeis.org/A300149
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: a(n) is the n-th k >= 1 whose "Erase or triple"
 *            trajectory reaches the empty string. Erasing every repeated
 *            digit leaves either nothing (the number disappears) or a string
 *            whose leading zero is dropped. A lone "0" survives as 0 and
 *            stays at 0 forever, so it does not count as disappearing....
 * Range:     u8 none, u16 n <= 3, u32 n <= 33333, u64 n <= 33333,
 *            u128 n <= 33333, big any n
 * Validated: full, pass, 33333 terms through n = 33333 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

/* Applies one step to x. Returns false if the number disappears (empty string). */
static bool A300149_next(seq_t x, seq_t *out)
{
    if (x == 0) { *out = 0; return true; }
    unsigned char dg[80];
    int len = 0;
    seq_t t = x;
    while (t > 0) {
        dg[len++] = (unsigned char)(long long)(t % 10);
        t /= 10;
    }
    int cnt[10] = {0,0,0,0,0,0,0,0,0,0};
    for (int i = 0; i < len; i++) cnt[dg[i]]++;
    bool dup = false;
    for (int d = 0; d < 10; d++) if (cnt[d] > 1) { dup = true; break; }
    if (!dup) { *out = x * 3; return true; }
    seq_t res = 0;
    int kept = 0;
    for (int i = len - 1; i >= 0; i--)
        if (cnt[dg[i]] == 1) { res = res * 10 + dg[i]; kept++; }
    if (kept == 0) return false;   /* empty string: disappeared */
    *out = res;                    /* a leading zero vanishes numerically */
    return true;
}

static bool A300149_disappears(seq_t x)
{
    seq_t t = x, h = x;
    for (;;) {
        if (!A300149_next(h, &h)) return true;
        if (!A300149_next(h, &h)) return true;
        A300149_next(t, &t);
        if (t == h) return false;
    }
}

seq_t a(idx_t n)
{
    static seq_t *cache = NULL;
    static size_t len = 0, cap = 0;
    static seq_t next_k = 1;
    size_t want = (size_t)n;
    if (cap == 0) {
        cap = 64;
        cache = mem_new(seq_t, cap);
    }
    while (len < want) {
        if (A300149_disappears(next_k)) {
            if (len == cap) {
                cap *= 2;
                cache = mem_resize(seq_t, cache, cap);
            }
            cache[len++] = next_k;
        }
        next_k++;
    }
    return cache[want - 1];
}
