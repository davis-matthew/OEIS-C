/*
 * A156175  A bisection of A002439.
 * https://oeis.org/A156175
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002439(2n), where A002439(m) = (-4)^m - Sum_{k=1..m}
 *            (-9)^k*C(2*m+1, 2*k)*A002439(m-k), A002439(0) = 1
 * Range:     u8 n <= 0, u16 n <= 1, u32 n <= 2, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 9 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A002439_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A002439_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *cache_a002439 = NULL;
static idx_t cache_size_a002439 = 0;
static seq_t *row_a002439 = NULL;
static idx_t row_cap_a002439 = 0;
static idx_t row_m_a002439 = 0;
static seq_t pow4_a002439 = 1;

static seq_t A002439_a(idx_t n) {
    if (n < cache_size_a002439) {
        return cache_a002439[n];
    }

    idx_t start = cache_size_a002439;
    idx_t new_size = n + 1;
    if (new_size < 2 * cache_size_a002439) {
        new_size = 2 * cache_size_a002439;
    }

    if (cache_a002439 == NULL) {
        cache_a002439 = A002439_alloc_zero(new_size);
    } else {
        cache_a002439 = A002439_grow_zero(cache_a002439, cache_size_a002439, new_size);
    }

    idx_t need = 2 * new_size + 2;
    if (row_a002439 == NULL) {
        row_a002439 = A002439_alloc_zero(need);
        row_a002439[0] = 1;
        row_a002439[1] = 1;
        row_m_a002439 = 1;
    } else if (need > row_cap_a002439) {
        row_a002439 = A002439_grow_zero(row_a002439, row_cap_a002439, need);
    }
    if (need > row_cap_a002439) {
        row_cap_a002439 = need;
    }

    seq_t *c = cache_a002439;
    seq_t *row = row_a002439;

    for (idx_t i = start; i < new_size; i++) {
        while (row_m_a002439 < 2 * i + 1) {
            for (idx_t j = row_m_a002439 + 1; j >= 1; j--) {
                row[j] += row[j - 1];
            }
            row_m_a002439++;
        }

        seq_t pos = 0, neg = 0;
        if (i % 2 == 0) {
            pos = pow4_a002439;
        } else {
            neg = pow4_a002439;
        }

        seq_t p9 = 1;
        for (idx_t k = 1; k <= i; k++) {
            p9 *= 9;
            seq_t t = row[2 * k] * p9 * c[i - k];
            if (k & 1) {
                pos += t;
            } else {
                neg += t;
            }
        }

        c[i] = pos - neg;
        pow4_a002439 *= 4;
    }

    cache_size_a002439 = new_size;
    return c[n];
}

seq_t a(idx_t n) {
    return A002439_a(2 * n);
}
