/*
 * A026371  a(n) = least k such that s(k) = n, where s = A026370.
 * https://oeis.org/A026371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A026370(k) = n; computed by a linear
 *            search over the memoized A026370
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A026370_a(idx_t n)
{
    static seq_t *seq      = NULL;
    static seq_t *sched    = NULL;
    static size_t *cnt      = NULL;
    static size_t seq_len       = 0;
    static size_t seq_cap       = 0;
    static size_t sched_cap     = 0;
    static size_t cnt_cap       = 0;
    static seq_t next_missing   = 1;

    if (seq_len == 0) {
        seq_cap   = 128;
        sched_cap = seq_cap;
        seq       = mem_new(seq_t, seq_cap);
        sched     = mem_new(seq_t, sched_cap);

        cnt_cap   = 1024;
        cnt       = (size_t *)calloc(cnt_cap, sizeof(size_t));

        seq[1] = 1;
        seq_len = 1;
        cnt[1] = 1;

        idx_t target = (idx_t)1 + 2*1 + 1;
        if (target >= sched_cap) {
            size_t new_cap = target + 128;
            sched = mem_resize(seq_t, sched, new_cap);
            mem_set(sched + sched_cap, 0, (new_cap - sched_cap) * sizeof(seq_t));
            sched_cap = new_cap;
        }
        sched[target] = 1;

        next_missing = 2;
    }

    while (seq_len < n) {
        idx_t idx = seq_len + 1;

        if ((size_t)idx >= seq_cap) {
            size_t new_cap = seq_cap * 2 + 128;
            seq   = mem_resize(seq_t, seq, new_cap);
            sched = mem_resize(seq_t, sched, new_cap);
            mem_set(sched + sched_cap, 0, (new_cap - sched_cap) * sizeof(seq_t));
            seq_cap   = new_cap;
            sched_cap = new_cap;
        }

        seq_t val;
        if (idx < sched_cap && sched[idx] != 0) {
            val = sched[idx];
        } else {
            val = next_missing;
        }

        seq[idx] = val;
        seq_len = idx;

        size_t vidx = (size_t)val;
        if (vidx >= cnt_cap) {
            size_t new_cap = vidx + 128 + (cnt_cap >> 1);
            cnt = (size_t *)realloc(cnt, new_cap * sizeof(size_t));
            memset(cnt + cnt_cap, 0, (new_cap - cnt_cap) * sizeof(size_t));
            cnt_cap = new_cap;
        }
        cnt[vidx]++;

        if (cnt[vidx] == 1) {
            idx_t target = (idx_t)val + 2*idx + 1;
            if (target >= sched_cap) {
                size_t new_cap = target + 128 + (sched_cap >> 1);
                sched = mem_resize(seq_t, sched, new_cap);
                mem_set(sched + sched_cap, 0, (new_cap - sched_cap) * sizeof(seq_t));
                sched_cap = new_cap;
            }
            if (sched[target] == 0)
                sched[target] = val;
        }

        if (vidx == (size_t)next_missing) {
            do {
                next_missing++;
            } while ((size_t)next_missing < cnt_cap && cnt[(size_t)next_missing] > 0);
            if ((size_t)next_missing >= cnt_cap) {
                size_t new_cap = (size_t)next_missing + 128 + (cnt_cap >> 1);
                cnt = (size_t *)realloc(cnt, new_cap * sizeof(size_t));
                memset(cnt + cnt_cap, 0, (new_cap - cnt_cap) * sizeof(size_t));
                cnt_cap = new_cap;
            }
        }
    }

    return seq[n];
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    idx_t k = 1;
    while (A026370_a(k) != target) {
        k++;
    }
    return (seq_t)k;
}
