/*
 * A398441  Irregular triangle in which the n-th row contains distinct values
 *          of A399722 that have the same periodicity 2^(A020914(n)-1).
 * https://oeis.org/A398441
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   row m lists the distinct c = A399722 values over parity vectors
 *            of the Collatz map x -> x/2 or (3x+1)/2 with m odd steps that
 *            first drop at t = A020914(m) steps. Found by DFS: even step
 *            keeps c; odd step c -> 3c + 2^t. A vector stops when 2^t > 3^i.
 *            Each row is sorted ascending and the n-th flatt...
 * Range:     u8 n <= 7, u16 n <= 314, u32 n <= 12448, u64 n <= 12448,
 *            u128 n <= 12448, big any n
 * Validated: full, pass, 12448 terms through n = 12448 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

typedef struct {
    seq_t *v;
    size_t n;
    size_t cap;
    idx_t m;
} A398441_ctx;

static void A398441_push(A398441_ctx *C, seq_t c)
{
    if (C->n == C->cap) {
        size_t nc = C->cap ? C->cap * 2 : 64;
        C->v = mem_resize(seq_t, C->v, nc);
        C->cap = nc;
    }
    C->v[C->n++] = c;
}

static void A398441_dfs(A398441_ctx *C, idx_t i, seq_t c, seq_t p2, seq_t p3)
{
    if (p2 > p3) {
        if (i == C->m) A398441_push(C, c);
        return;
    }
    if (i < C->m) {
        A398441_dfs(C, i + 1, c * 3 + p2, p2 * 2, p3 * 3);
    }
    A398441_dfs(C, i, c, p2 * 2, p3);
}

static void A398441_sort(seq_t *v, size_t n)
{
    static const size_t gaps[] = {1750, 701, 301, 132, 57, 23, 10, 4, 1};
    for (size_t g = 0; g < sizeof(gaps) / sizeof(gaps[0]); g++) {
        size_t gap = gaps[g];
        for (size_t i = gap; i < n; i++) {
            seq_t tmp = v[i];
            size_t j = i;
            while (j >= gap && v[j - gap] > tmp) {
                v[j] = v[j - gap];
                j -= gap;
            }
            v[j] = tmp;
        }
    }
}

seq_t a(idx_t n)
{
    idx_t rem = n;
    for (idx_t m = 1; m < 70; m++) {
        A398441_ctx C;
        C.v = NULL;
        C.n = 0;
        C.cap = 0;
        C.m = m;
        A398441_dfs(&C, 0, (seq_t)0, (seq_t)1, (seq_t)1);
        A398441_sort(C.v, C.n);
        /* dedup */
        size_t u = 0;
        for (size_t i = 0; i < C.n; i++) {
            if (u == 0 || C.v[u - 1] != C.v[i]) C.v[u++] = C.v[i];
        }
        if (rem <= (idx_t)u) {
            seq_t r = C.v[(size_t)(rem - 1)];
            mem_free(C.v);
            return r;
        }
        rem -= (idx_t)u;
        mem_free(C.v);
    }
    return (seq_t)0;
}
