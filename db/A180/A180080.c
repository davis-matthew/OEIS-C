/*
 * A180080  Record values in A180076.
 * https://oeis.org/A180080
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict left-to-right record value of A180076
 *            (A180076 computed by simulation; records found by scanning its
 *            terms)
 * Range:     u8 n <= 17, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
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

/* generator state: only the previous term is needed */
static seq_t A180076_prev;
static bool A180076_started = false;

/* returns the next term of A180076 (first call returns a(0) = 0) */
static seq_t A180076_next(void)
{
    if (!A180076_started) {
        A180076_started = true;
        A180076_hash_cap = 16384;
        A180076_hash_table = mem_new(A180076_hentry_t, A180076_hash_cap);
        if (!A180076_hash_table) exit(EXIT_FAILURE);
        for (size_t i = 0; i < A180076_hash_cap; ++i) A180076_hash_table[i].used = false;
        A180076_prev = (seq_t)0;
        A180076_hash_insert((seq_t)0);
        return A180076_prev;
    }
    seq_t prev = A180076_prev;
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
    A180076_prev = next;
    A180076_hash_insert(next);
    return next;
}

#define REC_CAP 4096
static seq_t rec_vals[REC_CAP];
static size_t rec_cnt = 0;
static seq_t rec_max;

seq_t a(idx_t n)
{
    size_t k = (size_t)n;
    while (rec_cnt < k && rec_cnt < REC_CAP) {
        seq_t v = A180076_next();
        if (rec_cnt == 0 || v > rec_max) {
            rec_max = v;
            rec_vals[rec_cnt++] = v;
        }
    }
    return rec_vals[k - 1];
}
