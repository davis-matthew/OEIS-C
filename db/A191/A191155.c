/*
 * A191155  Integers in (2+A191116)/3; contains A191116 as a proper
 *          subsequence.
 * https://oeis.org/A191155
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (x+2)/3 for the n-th term x of A191116 with x == 1 (mod
 *            3). A191116 is built in increasing order by merging the streams
 *            3x-2 and 4x+1
 * Range:     u8 n <= 9, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *S191155 = NULL;            /* terms of A191116 */
static size_t S_len = 0, S_cap = 0;
static size_t S_i = 1;                   /* next source for 3x-2 (x=1 gives 1, skip) */
static size_t S_j = 0;                   /* next source for 4x+1 */
static seq_t *R191155 = NULL;            /* terms of A191155 */
static size_t R_len = 0, R_cap = 0, S_scan = 0;

/* Append the next term of A191116 */
static void S_extend(void)
{
    if (S_len == S_cap) {
        size_t nc = S_cap ? S_cap * 2 : 64;
        S191155 = mem_resize(seq_t, S191155, nc);
        S_cap = nc;
    }
    if (S_len == 0) {
        S191155[0] = (seq_t)1;
        S_len = 1;
        return;
    }
    for (;;) {
        bool have1 = (S_i < S_len);
        seq_t c2 = (seq_t)4 * S191155[S_j] + (seq_t)1;   /* S_j < S_len always */
        seq_t c;
        if (have1) {
            seq_t c1 = (seq_t)3 * S191155[S_i] - (seq_t)2;
            if (c1 < c2) {
                c = c1;
                S_i++;
            } else if (c1 == c2) {
                c = c1;
                S_i++;
                S_j++;
            } else {
                c = c2;
                S_j++;
            }
        } else {
            c = c2;
            S_j++;
        }
        if (c > S191155[S_len - 1]) {
            S191155[S_len++] = c;
            return;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t want = (size_t)n;
    while (R_len < want) {
        while (S_scan >= S_len) S_extend();
        seq_t x = S191155[S_scan++];
        if (x % 3 == 1) {
            if (R_len == R_cap) {
                size_t nc = R_cap ? R_cap * 2 : 64;
                R191155 = mem_resize(seq_t, R191155, nc);
                R_cap = nc;
            }
            R191155[R_len++] = (x + 2) / 3;
        }
    }
    return R191155[want - 1];
}
