/*
 * A291546  a(n) = Sum_{k=1..n} A073659(k).
 * https://oeis.org/A291546
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A073659(k), where A073659(1)=1 and each
 *            later term is the smallest unused positive integer making the
 *            partial sum prime (greedy simulation, memoized)
 * Range:     u8 n <= 15, u16 n <= 256, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"
#include "../utils/is_prime_seq.h"

static seq_t *sums_arr = 0;
static size_t sums_cnt = 0, sums_cap = 0;
static unsigned char *used_arr = 0;
static size_t used_cap = 0;
static size_t low_unused = 1;

static void ensure_used(size_t m) {
    if (m < used_cap) return;
    size_t nc = used_cap ? used_cap : 1024;
    while (nc <= m) nc *= 2;
    unsigned char *p = (unsigned char *)realloc(used_arr, nc);
    for (size_t i = used_cap; i < nc; i++) p[i] = 0;
    used_arr = p;
    used_cap = nc;
}

static void push_sum(seq_t v) {
    if (sums_cnt >= sums_cap) {
        size_t nc = sums_cap ? sums_cap * 2 : 1024;
        if (sums_arr == 0) sums_arr = mem_new(seq_t, nc);
        else mem_resize(seq_t, sums_arr, nc);
        sums_cap = nc;
    }
    sums_arr[sums_cnt++] = v;
}

seq_t a(idx_t n) {
    if (sums_cnt == 0) {
        ensure_used(2);
        used_arr[1] = 1;
        low_unused = 2;
        push_sum((seq_t)1);
    }
    while (sums_cnt < (size_t)n) {
        seq_t S = sums_arr[sums_cnt - 1];
        size_t m = low_unused;
        for (;; m++) {
            ensure_used(m);
            if (!used_arr[m] && is_prime_seq(S + (seq_t)m)) break;
        }
        used_arr[m] = 1;
        ensure_used(low_unused);
        while (low_unused < used_cap && used_arr[low_unused]) low_unused++;
        push_sum(S + (seq_t)m);
    }
    return sums_arr[(size_t)n - 1];
}
