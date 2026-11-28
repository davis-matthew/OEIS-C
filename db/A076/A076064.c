/*
 * A076064  Initial members of groups in A076063.
 * https://oeis.org/A076064
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = first element of the n-th group in A076063 (group n has n
 *            numbers, sum divisible by the n-th composite); computed by
 *            greedy simulation
 * Range:     u8 n <= 23, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *a076064_firsts = NULL;
static size_t a076064_cap = 0;
static idx_t a076064_rows = 0;
static idx_t a076064_smallest = 1;
static idx_t a076064_comp = 3;
static uint8_t *a076064_used = NULL;
static size_t a076064_used_bytes = 0;

static bool a076064_is_used(idx_t x)
{
    size_t b = (size_t)(x >> 3);
    if (b >= a076064_used_bytes) return false;
    return (a076064_used[b] >> (x & 7)) & 1;
}

static void a076064_mark(idx_t x)
{
    size_t b = (size_t)(x >> 3);
    if (b >= a076064_used_bytes) {
        size_t nl = a076064_used_bytes ? a076064_used_bytes : 128;
        while (nl <= b) nl <<= 1;
        uint8_t *t = (uint8_t *)realloc(a076064_used, nl);
        if (!t) exit(1);
        memset(t + a076064_used_bytes, 0, nl - a076064_used_bytes);
        a076064_used = t;
        a076064_used_bytes = nl;
    }
    a076064_used[b] |= (uint8_t)(1u << (x & 7));
}

static bool a076064_composite(idx_t c)
{
    if (c < 4) return false;
    for (idx_t d = 2; d * d <= c; ++d)
        if (c % d == 0) return true;
    return false;
}

seq_t a(idx_t n)
{
    while (a076064_rows < n) {
        idx_t r = a076064_rows + 1;
        do { a076064_comp++; } while (!a076064_composite(a076064_comp));
        idx_t comp = a076064_comp;
        idx_t sum = 0;
        idx_t first = 0;
        for (idx_t i = 0; i + 1 < r; ++i) {
            while (a076064_is_used(a076064_smallest)) a076064_smallest++;
            idx_t v = a076064_smallest;
            if (i == 0) first = v;
            a076064_mark(v);
            sum = (sum + v) % comp;
            a076064_smallest++;
        }
        idx_t target = (comp - sum) % comp;
        while (a076064_is_used(a076064_smallest)) a076064_smallest++;
        idx_t cand = a076064_smallest;
        idx_t rem = cand % comp;
        idx_t diff = (target >= rem) ? (target - rem) : (target + comp - rem);
        cand += diff;
        while (a076064_is_used(cand)) cand += comp;
        a076064_mark(cand);
        if (r == 1) first = cand;
        if ((size_t)a076064_rows >= a076064_cap) {
            size_t nc = a076064_cap ? a076064_cap << 1 : 256;
            seq_t *t = mem_resize(seq_t, a076064_firsts, nc);
            if (!t) exit(1);
            a076064_firsts = t;
            a076064_cap = nc;
        }
        a076064_firsts[a076064_rows] = (seq_t)first;
        a076064_rows++;
    }
    return a076064_firsts[n - 1];
}
