/*
 * A190850  Integers in (1+A190807)/3; contains A190807 as a proper
 *          subsequence.
 * https://oeis.org/A190850
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1+x)/3 where x is the n-th term of A190807 with x == 2
 *            (mod 3); A190807: a(1)=1, x in a => 2x and 3x-1 in a (computed
 *            by heap search)
 * Range:     u8 n <= 41, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static void A190850_push(seq_t **ph, size_t *psz, size_t *pcap, seq_t v)
{
    if (*psz + 1 > *pcap) {
        size_t nc = *pcap ? *pcap * 2 : 64;
        if (*ph == NULL) *ph = mem_new(seq_t, nc);
        else *ph = mem_resize(seq_t, *ph, nc);
        *pcap = nc;
    }
    seq_t *h = *ph;
    size_t i = *psz;
    h[i] = v;
    while (i > 0) {
        size_t p = (i - 1) >> 1;
        if (h[p] <= h[i]) break;
        seq_t t = h[p]; h[p] = h[i]; h[i] = t;
        i = p;
    }
    (*psz)++;
}

static seq_t A190850_pop(seq_t *h, size_t *psz)
{
    seq_t v = h[0];
    size_t sz = *psz - 1;
    *psz = sz;
    if (sz == 0) return v;
    h[0] = h[sz];
    size_t i = 0;
    while (1) {
        size_t l = 2 * i + 1, r = l + 1, s = i;
        if (l < sz && h[l] < h[s]) s = l;
        if (r < sz && h[r] < h[s]) s = r;
        if (s == i) break;
        seq_t t = h[s]; h[s] = h[i]; h[i] = t;
        i = s;
    }
    return v;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t *heap = NULL;
    size_t sz = 0, cap = 0;
    A190850_push(&heap, &sz, &cap, (seq_t)1);
    seq_t prev = 0;
    bool prev_set = false;
    idx_t count = 0;
    while (sz > 0) {
        seq_t x = A190850_pop(heap, &sz);
        if (prev_set && x == prev) continue;
        prev = x;
        prev_set = true;
        if (x % 3 == 2) {
            ++count;
            if (count == n) {
                seq_t r = (x + 1) / 3;
                mem_free(heap);
                return r;
            }
        }
        seq_t d = x * 2;
        if (d / 2 == x) A190850_push(&heap, &sz, &cap, d);
        seq_t t = x * 3 - 1;
        if ((t + 1) / 3 == x) A190850_push(&heap, &sz, &cap, t);
    }
    mem_free(heap);
    return 0;
}
