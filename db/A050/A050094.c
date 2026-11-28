/*
 * A050094  Numbers k such that A050092(k) < A050092(k+1).
 * https://oeis.org/A050094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with b(k) < b(k+1), where b = A050092: b(1) = 1,
 *            b(n) = floor(b(n-1)/3) if positive and not already in the
 *            sequence, else 7*b(n-1)
 * Range:     u8 n <= 9, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A050092_t = NULL;
static size_t A050092_n = 0, A050092_cap = 0;
static idx_t *A050094_asc = NULL;
static size_t A050094_cnt = 0, A050094_cap = 0;
static size_t A050094_k = 1;

static bool A050092_seen(seq_t v) {
    for (size_t i = 0; i < A050092_n; ++i)
        if (A050092_t[i] == v) return true;
    return false;
}

static void A050092_extend(void) {
    if (A050092_n == A050092_cap) {
        size_t nc = A050092_cap ? A050092_cap * 2 : 64;
        A050092_t = mem_resize(seq_t, A050092_t, nc);
        A050092_cap = nc;
    }
    seq_t next;
    if (A050092_n == 0) {
        next = (seq_t)1;
    } else {
        seq_t prev = A050092_t[A050092_n - 1];
        seq_t d = prev / 3;
        if (d > (seq_t)0 && !A050092_seen(d)) next = d;
        else next = prev * (seq_t)7;
    }
    A050092_t[A050092_n++] = next;
}

seq_t a(idx_t n) {
    while (A050094_cnt < (size_t)n) {
        while (A050092_n < A050094_k + 1) A050092_extend();
        if (A050092_t[A050094_k - 1] < A050092_t[A050094_k]) {
            if (A050094_cnt == A050094_cap) {
                size_t nc = A050094_cap ? A050094_cap * 2 : 64;
                A050094_asc = (idx_t *)realloc(A050094_asc, nc * sizeof(idx_t));
                A050094_cap = nc;
            }
            A050094_asc[A050094_cnt++] = (idx_t)A050094_k;
        }
        ++A050094_k;
    }
    return (seq_t)A050094_asc[(size_t)n - 1];
}
