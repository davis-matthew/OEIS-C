/*
 * A191185  Integers in (-2+A191130)/4; contains A191130 as a proper
 *          subsequence.
 * https://oeis.org/A191185
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (g(k)-2)/4 where g = A191130 (g(1)=1; x in g => 3x, 4x+2
 *            in g) and g(k) == 2 (mod 4), taken in increasing order
 * Range:     u8 n <= 21, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A191185_g = NULL;
static size_t A191185_gn = 0, A191185_gcap = 0;
static seq_t *A191185_o = NULL;
static size_t A191185_on = 0, A191185_ocap = 0;
static size_t A191185_p3 = 0, A191185_p4 = 0;

static bool A191185_push_g(seq_t v)
{
    if (A191185_gn == A191185_gcap) {
        size_t nc = A191185_gcap ? A191185_gcap * 2 : 64;
        seq_t *t;
        if (A191185_g == NULL) t = mem_new(seq_t, nc);
        else t = mem_resize(seq_t, A191185_g, nc);
        if (!t) return false;
        A191185_g = t;
        A191185_gcap = nc;
    }
    A191185_g[A191185_gn++] = v;
    if ((v % 4) == 2) {
        if (A191185_on == A191185_ocap) {
            size_t nc = A191185_ocap ? A191185_ocap * 2 : 64;
            seq_t *t;
            if (A191185_o == NULL) t = mem_new(seq_t, nc);
            else t = mem_resize(seq_t, A191185_o, nc);
            if (!t) return false;
            A191185_o = t;
            A191185_ocap = nc;
        }
        A191185_o[A191185_on++] = (v - 2) / 4;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A191185_gn == 0) {
        if (!A191185_push_g((seq_t)1)) return (seq_t)0;
    }
    while (A191185_on < (size_t)n) {
        seq_t c3 = (seq_t)3 * A191185_g[A191185_p3];
        seq_t c4 = (seq_t)4 * A191185_g[A191185_p4] + (seq_t)2;
        seq_t next;
        if (c3 < c4) {
            next = c3; A191185_p3++;
        } else if (c4 < c3) {
            next = c4; A191185_p4++;
        } else {
            next = c3; A191185_p3++; A191185_p4++;
        }
        if (!A191185_push_g(next)) return (seq_t)0;
    }
    return A191185_o[(size_t)n - 1];
}
