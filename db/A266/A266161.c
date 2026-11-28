/*
 * A266161  Hamming weights of A266089.
 * https://oeis.org/A266161
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A000120(A266089(n)); A266089 built greedily by search:
 *            a(0)=0, each next term is the smallest unused number whose
 *            binary weight differs by exactly 1 from the previous term's
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static unsigned char *A266161_pc = NULL;   /* weights of computed terms */
static size_t A266161_cap = 0;
static size_t A266161_len = 0;
static unsigned char *A266161_used = NULL;
static size_t A266161_ucap = 0;
static uint64_t A266161_last = 0;
static uint64_t A266161_minfree = 0;

static unsigned A266161_pop(uint64_t v)
{
    unsigned c = 0;
    while (v) { c += (unsigned)(v & 1); v >>= 1; }
    return c;
}

static void A266161_ensure_used(uint64_t upto)
{
    if (upto < A266161_ucap) return;
    size_t nc = A266161_ucap ? A266161_ucap * 2 : 1024;
    while (nc <= upto) nc *= 2;
    unsigned char *p = (unsigned char *)realloc(A266161_used, nc);
    if (!p) exit(EXIT_FAILURE);
    memset(p + A266161_ucap, 0, nc - A266161_ucap);
    A266161_used = p;
    A266161_ucap = nc;
}

static void A266161_push(uint64_t v)
{
    if (A266161_len >= A266161_cap) {
        size_t nc = A266161_cap ? A266161_cap * 2 : 1024;
        unsigned char *p = (unsigned char *)realloc(A266161_pc, nc);
        if (!p) exit(EXIT_FAILURE);
        A266161_pc = p;
        A266161_cap = nc;
    }
    A266161_ensure_used(v);
    A266161_used[v] = 1;
    A266161_pc[A266161_len++] = (unsigned char)A266161_pop(v);
    A266161_last = v;
    while (A266161_ensure_used(A266161_minfree), A266161_used[A266161_minfree])
        A266161_minfree++;
}

seq_t a(idx_t n)
{
    if (A266161_len == 0) A266161_push(0);
    while (A266161_len <= (size_t)n) {
        unsigned pp = A266161_pc[A266161_len - 1];
        uint64_t cand = A266161_minfree;
        for (;; ++cand) {
            A266161_ensure_used(cand);
            if (A266161_used[cand]) continue;
            unsigned pc = A266161_pop(cand);
            if (pc == pp + 1 || pc + 1 == pp) break;
        }
        A266161_push(cand);
    }
    return (seq_t)A266161_pc[n];
}
