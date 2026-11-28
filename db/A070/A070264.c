/*
 * A070264  Inverse permutation to that in A026098.
 * https://oeis.org/A070264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = position of n in A026098, found by building A026098
 *            directly. A026098 is 1, then for d = 2, 3, ...: block d lists,
 *            for primes p = prime(d), prime(d-1), ..., prime(1), the smallest
 *            multiple of p not used yet
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *pos_of = NULL;   /* pos_of[v] = position of v (0 = not yet placed) */
static size_t pos_cap = 0;
static uint64_t *pr = NULL;       /* primes */
static uint64_t *nxt = NULL;      /* next candidate multiple for each prime */
static size_t pr_cnt = 0, pr_cap = 0;
static uint64_t blocks_done = 0;
static uint64_t placed = 0;

static void ensure_cap(uint64_t v)
{
    if (v < pos_cap) return;
    size_t nc = pos_cap ? pos_cap : 64;
    while (nc <= v) nc *= 2;
    pos_of = (uint64_t *)realloc(pos_of, nc * sizeof(uint64_t));
    memset(pos_of + pos_cap, 0, (nc - pos_cap) * sizeof(uint64_t));
    pos_cap = nc;
}

static int is_used(uint64_t v)
{
    return v < pos_cap && pos_of[v] != 0;
}

static void place(uint64_t v)
{
    ensure_cap(v);
    pos_of[v] = ++placed;
}

static void add_prime(void)
{
    uint64_t c = pr_cnt ? pr[pr_cnt - 1] + 1 : 2;
    for (;; c++) {
        int ok = 1;
        for (size_t i = 0; i < pr_cnt && pr[i] * pr[i] <= c; i++)
            if (c % pr[i] == 0) { ok = 0; break; }
        if (ok) break;
    }
    if (pr_cnt == pr_cap) {
        pr_cap = pr_cap ? pr_cap * 2 : 32;
        pr = (uint64_t *)realloc(pr, pr_cap * sizeof(uint64_t));
        nxt = (uint64_t *)realloc(nxt, pr_cap * sizeof(uint64_t));
    }
    pr[pr_cnt] = c;
    nxt[pr_cnt] = c;
    pr_cnt++;
}

static void gen_block(void)
{
    uint64_t d = ++blocks_done;
    if (d == 1) { place(1); return; }
    while (pr_cnt < d) add_prime();
    for (uint64_t c = d; c >= 1; c--) {
        uint64_t p = pr[c - 1];
        uint64_t m = nxt[c - 1];
        while (is_used(m)) m += p;
        place(m);
        nxt[c - 1] = m + p;
    }
}

seq_t a(idx_t n)
{
    uint64_t v = (uint64_t)n;
    ensure_cap(v);
    while (pos_of[v] == 0) gen_block();
    return (seq_t)pos_of[v];
}
