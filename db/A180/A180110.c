/*
 * A180110  Numbers m such that A180076(m-2) < A180076(m-1) < A180076(m).
 * https://oeis.org/A180110
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th m >= 2 such that A180076(m-2) < A180076(m-1) <
 *            A180076(m); found by scanning m upward, using A180076 computed
 *            by simulation
 * Range:     u8 n <= 3, u16 n <= 163, u32 n <= 750, u64 n <= 750,
 *            u128 n <= 750, big any n
 * Validated: full, pass, 750 terms through n = 750 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

typedef struct {
    seq_t key;
    bool used;
} A180076_hentry_t;

static A180076_hentry_t *A180076_hash_table = NULL;
static size_t A180076_hash_cap = 0;
static size_t A180076_hash_count = 0;

static void A180076_hash_expand(void);

static void A180076_hash_insert(seq_t v)
{
    if (A180076_hash_count * 2 >= A180076_hash_cap) A180076_hash_expand();
    const seq_t PR = (seq_t)1234567;
    size_t h = (size_t)(v % PR) & (A180076_hash_cap - 1);
    while (A180076_hash_table[h].used) {
        if (A180076_hash_table[h].key == v) return;
        h = (h + 1) & (A180076_hash_cap - 1);
    }
    A180076_hash_table[h].used = true;
    A180076_hash_table[h].key = v;
    A180076_hash_count++;
}

static bool A180076_hash_contains(seq_t v)
{
    const seq_t PR = (seq_t)1234567;
    size_t h = (size_t)(v % PR) & (A180076_hash_cap - 1);
    while (A180076_hash_table[h].used) {
        if (A180076_hash_table[h].key == v) return true;
        h = (h + 1) & (A180076_hash_cap - 1);
    }
    return false;
}

static void A180076_hash_expand(void)
{
    size_t new_cap = (A180076_hash_cap == 0 ? 16384 : A180076_hash_cap << 1);
    A180076_hentry_t *new_tab = mem_new(A180076_hentry_t, new_cap);
    if (!new_tab) exit(EXIT_FAILURE);
    for (size_t i = 0; i < new_cap; ++i) new_tab[i].used = false;
    for (size_t i = 0; i < A180076_hash_cap; ++i) {
        if (A180076_hash_table[i].used) {
            seq_t v = A180076_hash_table[i].key;
            const seq_t PR = (seq_t)1234567;
            size_t h = (size_t)(v % PR) & (new_cap - 1);
            while (new_tab[h].used) h = (h + 1) & (new_cap - 1);
            new_tab[h].used = true;
            new_tab[h].key = v;
        }
    }
    mem_free(A180076_hash_table);
    A180076_hash_table = new_tab;
    A180076_hash_cap = new_cap;
}

static seq_t *A180076_seq = NULL;
static size_t A180076_seq_cap = 0;
static size_t A180076_seq_len = 0;

static void A180076_seq_ensure(size_t n)
{
    if (A180076_seq_cap >= n + 1) return;
    size_t new_cap = (A180076_seq_cap == 0 ? 16 : A180076_seq_cap << 1);
    while (new_cap <= n) new_cap <<= 1;
    seq_t *new_seq = mem_new(seq_t, new_cap);
    if (!new_seq) exit(EXIT_FAILURE);
    if (A180076_seq) {
        for (size_t i = 0; i < A180076_seq_len; ++i) new_seq[i] = A180076_seq[i];
        mem_free(A180076_seq);
    }
    A180076_seq = new_seq;
    A180076_seq_cap = new_cap;
}

static seq_t A180076_a(idx_t n)
{
    if (A180076_seq_len == 0) {
        A180076_seq_ensure(0);
        A180076_seq[0] = (seq_t)0;
        A180076_seq_len = 1;
        A180076_hash_cap = 16384;
        A180076_hash_table = mem_new(A180076_hentry_t, A180076_hash_cap);
        if (!A180076_hash_table) exit(EXIT_FAILURE);
        for (size_t i = 0; i < A180076_hash_cap; ++i) A180076_hash_table[i].used = false;
        A180076_hash_insert((seq_t)0);
    }

    for (size_t i = A180076_seq_len; i <= (size_t)n; ++i) {
        seq_t prev = A180076_seq[i - 1];
        seq_t next = 0;
        bool found = false;
        size_t len = 0;
        seq_t tmp = prev;
        do { len++; tmp >>= 1; } while (tmp != 0);

        for (size_t start = 0; start < len; ++start) {
            seq_t val = 0;
            for (size_t end = start; end < len; ++end) {
                seq_t bit = (prev >> (len - 1 - end)) & (seq_t)1;
                val = (val << 1) | bit;
                if (!A180076_hash_contains(val)) {
                    if (!found || val < next) {
                        next = val;
                        found = true;
                    }
                }
            }
        }
        if (!found) next = prev * (seq_t)3 + (seq_t)1;

        A180076_seq_ensure(i);
        A180076_seq[i] = next;
        A180076_seq_len = i + 1;
        A180076_hash_insert(next);
    }
    return A180076_seq[(size_t)n];
}

static idx_t *res_terms = NULL;
static size_t res_count = 0;
static size_t res_cap = 0;
static idx_t res_next_m = 2;

seq_t a(idx_t n)
{
    while (res_count < (size_t)n) {
        idx_t m = res_next_m++;
        seq_t x = A180076_a(m - 2);
        seq_t y = A180076_a(m - 1);
        seq_t z = A180076_a(m);
        if (x < y && y < z) {
            if (res_count >= res_cap) {
                size_t nc = res_cap ? res_cap * 2 : 64;
                idx_t *nt = (idx_t *)malloc(nc * sizeof(idx_t));
                if (!nt) exit(EXIT_FAILURE);
                for (size_t i = 0; i < res_count; ++i) nt[i] = res_terms[i];
                free(res_terms);
                res_terms = nt;
                res_cap = nc;
            }
            res_terms[res_count++] = m;
        }
    }
    return (seq_t)res_terms[(size_t)n - 1];
}
