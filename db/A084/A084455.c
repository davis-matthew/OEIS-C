/*
 * A084455  Permutation of Z, obtained by reflecting the juggling sequence
 *          A084452 from positive to negative numbers (with zero thrown at
 *          beat 0), folded to N with functions N2Z and Z2N.
 * https://oeis.org/A084455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   Let h = A084452 (throw heights; h(m) = 0 means a fixed point).
 *            Define the permutation p of Z: p(0)=0; p(m)=m+h(m) for m>=1;
 *            p(-k)=k for k=1..3; for k>3, p(-k)=-m where m+h(m)=k. Then a(n)
 *            = Z2N(p(N2Z(n))), with N2Z: 1,2,3,4,5,... -> 0,1,-1,2,-2,... and
 *            Z2N its inverse. Computed by simulation of A...
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/pow2.h"
#include "../utils/mem.h"

static seq_t *A084452_st = NULL;
static size_t A084452_len = 0, A084452_cap = 0;
static size_t *A084452_tab = NULL;
static size_t A084452_tsz = 0;

static size_t A084452_hash(seq_t x)
{
    uint64_t lo = (uint64_t)(unsigned long long)(x & (seq_t)0xFFFFFFFFu);
    uint64_t hi = (uint64_t)(unsigned long long)((x >> 32) & (seq_t)0xFFFFFFFFu);
    uint64_t h = (hi << 32) | lo;
    h ^= h >> 33; h *= 0xff51afd7ed558ccdULL; h ^= h >> 33;
    return (size_t)h;
}

static void A084452_tab_insert(size_t idx)
{
    size_t m = A084452_tsz - 1;
    size_t p = A084452_hash(A084452_st[idx]) & m;
    while (A084452_tab[p]) p = (p + 1) & m;
    A084452_tab[p] = idx + 1;
}

static bool A084452_used(seq_t v)
{
    size_t m = A084452_tsz - 1;
    size_t p = A084452_hash(v) & m;
    while (A084452_tab[p]) {
        if (A084452_st[A084452_tab[p] - 1] == v) return true;
        p = (p + 1) & m;
    }
    return false;
}

static int A084452_pop3(seq_t x)
{
    int c = 0;
    while (x > 0 && c < 3) { if ((x & 1) != 0) c++; x >>= 1; }
    return c;
}

static void A084452_grow_table(void)
{
    size_t nt = A084452_tsz ? A084452_tsz * 2 : 1024;
    if (A084452_tab) free(A084452_tab);
    A084452_tab = (size_t *)calloc(nt, sizeof(size_t));
    if (!A084452_tab) exit(EXIT_FAILURE);
    A084452_tsz = nt;
    for (size_t i = 0; i < A084452_len; ++i) A084452_tab_insert(i);
}

static void A084452_ensure(size_t need)
{
    if (A084452_len == 0) {
        A084452_cap = 1024;
        A084452_st = mem_new(seq_t, A084452_cap);
        if (!A084452_st) exit(EXIT_FAILURE);
        A084452_st[0] = (seq_t)7;
        A084452_len = 1;
        A084452_grow_table();
    }
    if (need < A084452_len) return;
    if (need + 1 > A084452_cap) {
        size_t nc = A084452_cap * 2;
        if (nc < need + 1) nc = need + 1;
        seq_t *t = mem_resize(seq_t, A084452_st, nc);
        if (!t) exit(EXIT_FAILURE);
        A084452_st = t;
        A084452_cap = nc;
    }
    while (A084452_len <= need) {
        if ((A084452_len + 1) * 2 > A084452_tsz) A084452_grow_table();
        seq_t prev = A084452_st[A084452_len - 1];
        seq_t next;
        if ((prev & 1) == 0) {
            next = prev >> 1;
        } else {
            seq_t base = prev >> 1;
            idx_t e = 0;
            while (1) {
                next = base + pow2(e);
                if (!A084452_used(next) && A084452_pop3(next) >= 3) break;
                ++e;
            }
        }
        A084452_st[A084452_len] = next;
        A084452_tab_insert(A084452_len);
        ++A084452_len;
    }
}

static seq_t A084452_a(idx_t n)
{
    A084452_ensure((size_t)n);
    seq_t s = A084452_st[(size_t)n - 1];
    if ((s & 1) == 0) return (seq_t)0;
    seq_t t = A084452_st[(size_t)n];
    seq_t d = t - (s >> 1);
    seq_t e = 0;
    while (d > 1) { d >>= 1; ++e; }
    return e + 1;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    if ((n & 1) == 0) {
        idx_t m = n / 2;
        seq_t p = (seq_t)m + A084452_a(m);
        return p * 2;
    } else {
        idx_t k = (n - 1) / 2;
        if (k <= 3) return (seq_t)(2 * k);
        A084452_ensure((size_t)k);
        idx_t m = k;
        while (m >= 1) {
            if ((seq_t)m + A084452_a(m) == (seq_t)k) break;
            --m;
        }
        return (seq_t)m * 2 + 1;
    }
}
