/*
 * A268529  Records in A268642.
 * https://oeis.org/A268529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   records (left-to-right maxima) of Seelmann's sequence A268642:
 *            b(1)=1, b(k+1)=ceil(b(k)/2) unless already seen, else 3*b(k);
 *            computed by simulation with a hash set
 * Range:     u8 n <= 8, u16 n <= 31, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 41 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A268529_tab = NULL;
static size_t A268529_cap = 0;
static size_t A268529_cnt = 0;
static seq_t *A268529_rec = NULL;
static size_t A268529_rec_len = 0;
static size_t A268529_rec_cap = 0;
static seq_t A268529_cur = 0;
static seq_t A268529_max = 0;

static size_t A268529_hash(seq_t x, size_t cap)
{
    unsigned long long lo = (unsigned long long)(x & (seq_t)0xFFFF);
    unsigned long long m1 = (unsigned long long)((x >> 16) & (seq_t)0xFFFF);
    unsigned long long m2 = (unsigned long long)(((x >> 16) >> 16) & (seq_t)0xFFFF);
    unsigned long long m3 = (unsigned long long)((((x >> 16) >> 16) >> 16) & (seq_t)0xFFFF);
    unsigned long long h = lo + m1 * 65537ULL + m2 * 4294967311ULL + m3 * 1000003ULL;
    h *= 0x9E3779B97F4A7C15ULL;
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ULL;
    h ^= h >> 32;
    return (size_t)(h & (unsigned long long)(cap - 1));
}

static bool A268529_has(seq_t x)
{
    size_t i = A268529_hash(x, A268529_cap);
    while (A268529_tab[i] != (seq_t)0) {
        if (A268529_tab[i] == x)
            return true;
        i = (i + 1) & (A268529_cap - 1);
    }
    return false;
}

static void A268529_raw_insert(seq_t *tab, size_t cap, seq_t x)
{
    size_t i = A268529_hash(x, cap);
    while (tab[i] != (seq_t)0) {
        if (tab[i] == x)
            return;
        i = (i + 1) & (cap - 1);
    }
    tab[i] = x;
}

static void A268529_insert(seq_t x)
{
    if ((A268529_cnt + 1) * 2 > A268529_cap) {
        size_t ncap = A268529_cap * 2;
        seq_t *nt = mem_new(seq_t, ncap);
        for (size_t i = 0; i < A268529_cap; ++i)
            if (A268529_tab[i] != (seq_t)0)
                A268529_raw_insert(nt, ncap, A268529_tab[i]);
        mem_free(A268529_tab);
        A268529_tab = nt;
        A268529_cap = ncap;
    }
    A268529_raw_insert(A268529_tab, A268529_cap, x);
    ++A268529_cnt;
}

static void A268529_push_record(seq_t x)
{
    if (A268529_rec_len == A268529_rec_cap) {
        size_t ncap = A268529_rec_cap * 2;
        seq_t *nr = mem_new(seq_t, ncap);
        for (size_t i = 0; i < A268529_rec_len; ++i)
            nr[i] = A268529_rec[i];
        mem_free(A268529_rec);
        A268529_rec = nr;
        A268529_rec_cap = ncap;
    }
    A268529_rec[A268529_rec_len++] = x;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;

    if (!A268529_tab) {
        A268529_cap = 64;
        A268529_tab = mem_new(seq_t, A268529_cap);
        A268529_rec_cap = 16;
        A268529_rec = mem_new(seq_t, A268529_rec_cap);
        A268529_insert((seq_t)1);
        A268529_cur = (seq_t)1;
        A268529_max = (seq_t)1;
        A268529_push_record((seq_t)1);
    }

    while ((idx_t)A268529_rec_len < n) {
        seq_t prev = A268529_cur;
        seq_t cand = (prev >> 1) + (prev & (seq_t)1);
        seq_t next = A268529_has(cand) ? (seq_t)(prev * (seq_t)3) : cand;
        A268529_insert(next);
        A268529_cur = next;
        if (next > A268529_max) {
            A268529_max = next;
            A268529_push_record(next);
        }
    }
    return A268529_rec[(size_t)(n - 1)];
}
