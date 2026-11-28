/*
 * A153241  Balance of general trees as ordered by A014486, variant B.
 * https://oeis.org/A153241
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = R - L, where for the n-th tree of A014486 L and R are the
 *            total node counts of the left and right halves of the root's
 *            subtrees; if the root degree is odd and L = R, a(n) is instead
 *            the balance of the center subtree (computed recursively). a(0) =
 *            0
 * Range:     i8 n <= 8, i16 n <= 625, i32 n <= 2055, i64 n <= 2055,
 *            i128 n <= 2055, big any n
 * Validated: full, pass, 2056 terms through n = 2055 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A014486_cache = NULL;
static size_t A014486_cache_size = 0;
static size_t A014486_cache_cap = 0;
static idx_t A014486_next_k = 1;

static void A014486_ensure(size_t need)
{
    if (need <= A014486_cache_cap)
        return;
    size_t newcap = A014486_cache_cap ? A014486_cache_cap * 2 : 16;
    while (newcap < need)
        newcap <<= 1;
    seq_t *newptr = mem_resize(seq_t, A014486_cache, newcap);
    if (!newptr)
        return;
    A014486_cache = newptr;
    A014486_cache_cap = newcap;
}

static void A014486_gen(int L, int pos, int ones_used, int zeros_used, seq_t current)
{
    if (pos == L) {
        A014486_ensure(A014486_cache_size + 1);
        if (A014486_cache_cap >= A014486_cache_size + 1)
            A014486_cache[A014486_cache_size++] = current;
        return;
    }
    if (zeros_used < ones_used && zeros_used < L / 2)
        A014486_gen(L, pos + 1, ones_used, zeros_used + 1, current << 1);
    if (ones_used < L / 2)
        A014486_gen(L, pos + 1, ones_used + 1, zeros_used, (current << 1) | 1);
}

static seq_t A014486_a(idx_t n)
{
    if (A014486_cache_size == 0) {
        A014486_cache_cap = 16;
        A014486_cache = mem_new(seq_t, A014486_cache_cap);
        if (!A014486_cache)
            return (seq_t)0;
        A014486_cache[0] = (seq_t)0;
        A014486_cache_size = 1;
    }
    if ((idx_t)n < (idx_t)A014486_cache_size)
        return A014486_cache[n];
    while ((idx_t)n >= (idx_t)A014486_cache_size) {
        int k = (int)A014486_next_k;
        A014486_gen(2 * k, 1, 1, 0, (seq_t)1);
        ++A014486_next_k;
    }
    return A014486_cache[n];
}

/* balance of the forest of children spanning bits [s,e) */
static long long A153241_bal(const unsigned char *bits, int s, int e)
{
    int cs[40], ce[40];
    int d = 0, depth = 0, i, start = s;
    for (i = s; i < e; i++) {
        if (bits[i]) {
            if (depth == 0) start = i;
            depth++;
        } else {
            depth--;
            if (depth == 0) {
                cs[d] = start;
                ce[d] = i + 1;
                d++;
            }
        }
    }
    if (d == 0) return 0;
    int h = d / 2;
    long long L = 0, R = 0;
    for (i = 0; i < h; i++)
        L += (ce[i] - cs[i]) / 2 + 1;
    for (i = d - h; i < d; i++)
        R += (ce[i] - cs[i]) / 2 + 1;
    if ((d & 1) && L == R)
        return A153241_bal(bits, cs[h] + 1, ce[h] - 1);
    return R - L;
}

seq_t a(idx_t n)
{
    seq_t v = A014486_a(n);
    if (v == 0) return (seq_t)0;
    unsigned long long x = (unsigned long long)v;
    int ones = 0;
    unsigned long long t;
    for (t = x; t; t >>= 1)
        ones += (int)(t & 1);
    int len = 2 * ones;
    unsigned char bits[70];
    int i;
    for (i = 0; i < len; i++)
        bits[i] = (unsigned char)((x >> (len - 1 - i)) & 1);
    return (seq_t)A153241_bal(bits, 0, len);
}
