/*
 * A026359  a(n) = least k such that s(k) = n, where s = A026358.
 * https://oeis.org/A026359
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A026358(k) = n; computed by simulating
 *            A026358 (repeats occur exactly at indices v+2m-2 for each first
 *            occurrence v at m, other indices introduce the next new value)
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static idx_t *g_first = NULL;  /* g_first[d] = index of first occurrence of value d */
static size_t g_first_cap = 0;
static idx_t g_D = 0;          /* distinct values so far */
static idx_t g_i = 0;          /* last index simulated */
static idx_t *g_q = NULL;      /* pending repeat indices, strictly increasing */
static size_t g_q_cap = 0, g_head = 0, g_tail = 0;

seq_t a(idx_t n)
{
    while (g_D < n) {
        idx_t i = ++g_i;
        if (g_head < g_tail && g_q[g_head] == i) {
            g_head++;
            continue;
        }
        g_D++;
        if ((size_t)g_D >= g_first_cap) {
            size_t nc = g_first_cap ? g_first_cap * 2 : 1024;
            g_first = (idx_t *)realloc(g_first, nc * sizeof(idx_t));
            g_first_cap = nc;
        }
        g_first[g_D] = i;
        idx_t target = g_D + 2 * i - 2;
        if (target > i) {
            if (g_tail >= g_q_cap) {
                if (g_head > 0) {
                    size_t len = g_tail - g_head;
                    for (size_t j = 0; j < len; j++) g_q[j] = g_q[g_head + j];
                    g_head = 0;
                    g_tail = len;
                }
                if (g_tail >= g_q_cap) {
                    size_t nc = g_q_cap ? g_q_cap * 2 : 1024;
                    g_q = (idx_t *)realloc(g_q, nc * sizeof(idx_t));
                    g_q_cap = nc;
                }
            }
            g_q[g_tail++] = target;
        }
    }
    return (seq_t)g_first[n];
}
