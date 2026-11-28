/*
 * A119023  Smallest number m such that the binary representation of n is
 *          contained in the concatenation of the first m terms of A118605.
 * https://oeis.org/A119023
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = least m such that bin(n) is a substring of the first m
 *            bits of A118605 (search over the generated 0/1 sequence A118605)
 * Range:     u8 n <= 27, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    int link;
    int next[2];
    int len;
} A119023_st;

static A119023_st *A119023_sa = NULL;
static size_t A119023_sa_cap = 0, A119023_sa_size = 0;
static int A119023_last = 0;
static unsigned char *A119023_bits = NULL;
static size_t A119023_bits_cap = 0, A119023_blen = 0;

static void A119023_ensure(size_t need)
{
    if (need <= A119023_sa_cap) return;
    size_t cap = A119023_sa_cap ? A119023_sa_cap : 8;
    while (cap < need) cap <<= 1;
    A119023_sa = (A119023_st *)realloc(A119023_sa, cap * sizeof(A119023_st));
    A119023_sa_cap = cap;
}

static void A119023_extend(int c)
{
    A119023_ensure(A119023_sa_size + 2);
    int cur = (int)A119023_sa_size++;
    A119023_sa[cur].len = A119023_sa[A119023_last].len + 1;
    A119023_sa[cur].next[0] = A119023_sa[cur].next[1] = -1;
    int p = A119023_last;
    while (p != -1 && A119023_sa[p].next[c] == -1) {
        A119023_sa[p].next[c] = cur;
        p = A119023_sa[p].link;
    }
    if (p == -1) {
        A119023_sa[cur].link = 0;
    } else {
        int q = A119023_sa[p].next[c];
        if (A119023_sa[p].len + 1 == A119023_sa[q].len) {
            A119023_sa[cur].link = q;
        } else {
            int clone = (int)A119023_sa_size++;
            A119023_sa[clone].len = A119023_sa[p].len + 1;
            A119023_sa[clone].next[0] = A119023_sa[q].next[0];
            A119023_sa[clone].next[1] = A119023_sa[q].next[1];
            A119023_sa[clone].link = A119023_sa[q].link;
            while (p != -1 && A119023_sa[p].next[c] == q) {
                A119023_sa[p].next[c] = clone;
                p = A119023_sa[p].link;
            }
            A119023_sa[q].link = A119023_sa[cur].link = clone;
        }
    }
    A119023_last = cur;
}

static void A119023_push(int b)
{
    if (A119023_blen >= A119023_bits_cap) {
        size_t cap = A119023_bits_cap ? A119023_bits_cap * 2 : 64;
        A119023_bits = (unsigned char *)realloc(A119023_bits, cap);
        A119023_bits_cap = cap;
    }
    A119023_bits[A119023_blen++] = (unsigned char)b;
    A119023_extend(b);
}

static void A119023_grow(size_t target)
{
    if (A119023_blen == 0) {
        A119023_ensure(4);
        A119023_sa[0].len = 0;
        A119023_sa[0].link = -1;
        A119023_sa[0].next[0] = A119023_sa[0].next[1] = -1;
        A119023_sa_size = 1;
        A119023_last = 0;
        A119023_push(0);
        A119023_push(1);
    }
    while (A119023_blen < target) {
        uint64_t i = (uint64_t)A119023_blen;
        unsigned char pat[70];
        int pl = 0;
        uint64_t t = i;
        while (t) { pat[pl++] = (unsigned char)(t & 1); t >>= 1; }
        int cur = 0;
        bool ok = true;
        for (int k = pl - 1; k >= 0; --k) {
            cur = A119023_sa[cur].next[pat[k]];
            if (cur == -1) { ok = false; break; }
        }
        A119023_push(ok ? 1 : 0);
    }
}

seq_t a(idx_t n)
{
    unsigned char pat[70];
    int pl = 0;
    if (n == 0) {
        pat[pl++] = 0;
    } else {
        idx_t t = n;
        while (t) { pat[pl++] = (unsigned char)(t & 1); t >>= 1; }
    }
    /* pat is reversed (LSB first) */
    size_t start = 0;
    size_t target = 64;
    for (;;) {
        A119023_grow(target);
        while (start + (size_t)pl <= A119023_blen) {
            int k = 0;
            while (k < pl && A119023_bits[start + k] == pat[pl - 1 - k]) ++k;
            if (k == pl) return (seq_t)(start + (size_t)pl);
            ++start;
        }
        target = A119023_blen * 2;
    }
}
