/*
 * A181160  Where records occur in A181159: a(n) occurs later than all
 *          positive integers k < a(n) in A181157.
 * https://oeis.org/A181160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  more, nonn
 * Formula:   computed by simulation. Generate A181157 term by term; a(n) is
 *            the n-th value v whose first occurrence in A181157 is later than
 *            the first occurrences of all k < v
 * Range:     u8 n <= 38, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static idx_t *A181160_suf = NULL;
static idx_t *A181160_first = NULL;
static size_t A181160_cap = 0;
static idx_t A181160_cur = 0;
static idx_t A181160_vcheck = 1;
static idx_t A181160_maxpos = 0;
static idx_t *A181160_rec = NULL;
static size_t A181160_nrec = 0;
static size_t A181160_reccap = 0;

static void A181160_ensure(idx_t need)
{
    size_t want = (size_t)need + 2;
    if (want <= A181160_cap)
        return;
    size_t nc = A181160_cap ? A181160_cap : 64;
    while (nc < want)
        nc *= 2;
    A181160_suf = (idx_t *)realloc(A181160_suf, nc * sizeof(idx_t));
    A181160_first = (idx_t *)realloc(A181160_first, nc * sizeof(idx_t));
    for (size_t i = A181160_cap; i < nc; ++i) {
        A181160_suf[i] = 0;
        A181160_first[i] = 0;
    }
    A181160_cap = nc;
}

static void A181160_step(void)
{
    idx_t cur = ++A181160_cur;
    A181160_ensure(cur + 1);
    idx_t acur = cur;
    for (idx_t k = 2; k <= cur; ++k) {
        idx_t bound = cur / k;
        if (A181160_suf[k] > bound - 1) {
            acur = k - 1;
            break;
        }
    }
    if (A181160_first[acur] == 0)
        A181160_first[acur] = cur;
    for (idx_t k = 2; k <= acur; ++k)
        A181160_suf[k] += 1;
}

seq_t a(idx_t n)
{
    while (A181160_nrec < (size_t)n) {
        idx_t v = A181160_vcheck;
        A181160_ensure(v + 1);
        while (A181160_first[v] == 0) {
            A181160_step();
            A181160_ensure(v + 1);
        }
        if (A181160_first[v] > A181160_maxpos) {
            A181160_maxpos = A181160_first[v];
            if (A181160_nrec >= A181160_reccap) {
                A181160_reccap = A181160_reccap ? A181160_reccap * 2 : 64;
                A181160_rec = (idx_t *)realloc(A181160_rec, A181160_reccap * sizeof(idx_t));
            }
            A181160_rec[A181160_nrec++] = v;
        }
        A181160_vcheck++;
    }
    return (seq_t)A181160_rec[n - 1];
}
