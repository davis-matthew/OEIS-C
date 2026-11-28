/*
 * A266118  a(n) = index of n in A266117 or 0 if n is not present in that
 *          sequence.
 * https://oeis.org/A266118
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = index of n in A266117 (0 if absent); computed by
 *            generating A266117 greedily: a(1)=1, a(k)=least unused j with
 *            a(k-1)*j having no repeated nonzero digit in factorial base
 * Range:     u8 n <= 12, u16 n <= 148, u32 n <= 12634, u64 n <= 12634,
 *            u128 n <= 12634, big any n
 * Validated: full, pass, 12634 terms through n = 12634 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "../utils/mem.h"

static bool A266118_good(seq_t x, seq_t y)
{
    seq_t tmp = x * y;
    bool seen[1024];
    memset(seen, 0, sizeof(seen));
    for (unsigned k = 1; tmp != 0; ++k) {
        seq_t mod = (seq_t)(k + 1);
        seq_t digit = tmp % mod;
        tmp /= mod;
        if (digit == 0) continue;
        unsigned d = (unsigned)(long long)digit;
        if (d >= 1024) continue;
        if (seen[d]) return false;
        seen[d] = true;
    }
    return true;
}

static seq_t *A266118_seq = NULL;
static size_t A266118_cap = 0;
static size_t A266118_len = 0;
static uint64_t *A266118_pos = NULL;   /* pos[v] = 1-based index of v, 0 if unused */
static size_t A266118_pcap = 0;
static uint64_t A266118_next = 1;

static void A266118_ensure_pos(size_t needed)
{
    if (A266118_pcap >= needed) return;
    size_t nc = A266118_pcap ? A266118_pcap * 2 : 1024;
    if (nc < needed) nc = needed;
    uint64_t *t = (uint64_t *)realloc(A266118_pos, nc * sizeof(uint64_t));
    if (!t) abort();
    memset(t + A266118_pcap, 0, (nc - A266118_pcap) * sizeof(uint64_t));
    A266118_pos = t;
    A266118_pcap = nc;
}

static void A266118_push(uint64_t v)
{
    if (A266118_len + 1 > A266118_cap) {
        size_t nc = A266118_cap ? A266118_cap * 2 : 1024;
        seq_t *t = mem_resize(seq_t, A266118_seq, nc);
        if (!t) abort();
        A266118_seq = t;
        A266118_cap = nc;
    }
    A266118_seq[A266118_len] = (seq_t)v;
    A266118_len++;
    A266118_ensure_pos((size_t)v + 1);
    A266118_pos[v] = (uint64_t)A266118_len;
}

static void A266118_step(void)
{
    if (A266118_len == 0) {
        A266118_ensure_pos(2);
        A266118_push(1);
        A266118_next = 2;
        return;
    }
    seq_t prev = A266118_seq[A266118_len - 1];
    uint64_t cand = A266118_next;
    for (;;) {
        A266118_ensure_pos((size_t)cand + 1);
        if (A266118_pos[cand] == 0 && A266118_good(prev, (seq_t)cand)) break;
        ++cand;
    }
    A266118_push(cand);
    for (;;) {
        A266118_ensure_pos((size_t)A266118_next + 1);
        if (A266118_pos[A266118_next] == 0) break;
        ++A266118_next;
    }
}

seq_t a(idx_t n)
{
    const size_t LIMIT = 200000;
    if (n == 0) return 0;
    for (;;) {
        if (n < (idx_t)A266118_pcap && A266118_pos[n] != 0)
            return (seq_t)A266118_pos[n];
        if (A266118_len >= LIMIT) return 0;
        A266118_step();
    }
}
