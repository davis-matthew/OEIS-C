/*
 * A191179  Integers in (2+A191127)/4; contains A191127 as a proper
 *          subsequence.
 * https://oeis.org/A191179
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (2+x)/4 where x runs through the terms of A191127
 *            (closure of 1 under x->3x, x->4x-2) with x == 2 (mod 4), in
 *            increasing order; computed by merge generation
 * Range:     u8 n <= 23, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191179_s = NULL;   /* A191127 terms */
static size_t A191179_slen = 0, A191179_scap = 0;
static size_t A191179_p3 = 0, A191179_p4 = 0;
static seq_t *A191179_r = NULL;   /* results */
static size_t A191179_rlen = 0, A191179_rcap = 0;

static void A191179_push_r(seq_t v)
{
    if (A191179_rlen == A191179_rcap) {
        A191179_rcap <<= 1;
        A191179_r = mem_resize(seq_t, A191179_r, A191179_rcap);
    }
    A191179_r[A191179_rlen++] = v;
}

static void A191179_push_s(seq_t v)
{
    if (A191179_slen == A191179_scap) {
        A191179_scap <<= 1;
        A191179_s = mem_resize(seq_t, A191179_s, A191179_scap);
    }
    A191179_s[A191179_slen++] = v;
    if (v % 4 == 2) A191179_push_r((v + 2) / 4);
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A191179_s == NULL) {
        A191179_scap = 64;
        A191179_s = mem_new(seq_t, A191179_scap);
        A191179_rcap = 64;
        A191179_r = mem_new(seq_t, A191179_rcap);
        A191179_push_s((seq_t)1);
    }
    while ((idx_t)A191179_rlen < n) {
        seq_t c3 = (seq_t)3 * A191179_s[A191179_p3];
        seq_t c4 = (seq_t)4 * A191179_s[A191179_p4] - (seq_t)2;
        seq_t m = c3 < c4 ? c3 : c4;
        if (c3 == m) A191179_p3++;
        if (c4 == m) A191179_p4++;
        A191179_push_s(m);
    }
    return A191179_r[n - 1];
}
