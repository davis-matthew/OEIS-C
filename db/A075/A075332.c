/*
 * A075332  Differences of pairs in A075329.
 * https://oeis.org/A075332
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = s_n - r_n, where (r_n, s_n) are the pairs of A075329,
 *            built greedily by search: r is the smallest unused number, s the
 *            smallest s >= 2r+1 with s, s+r, s-r all unused
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint8_t *A075332_used = NULL;
static size_t A075332_used_cap = 0;
static size_t A075332_next_r = 1;

static seq_t *A075332_seq = NULL;
static size_t A075332_seq_cap = 0;
static size_t A075332_seq_len = 0;

static void A075332_ensure(size_t i)
{
    if (i >= A075332_used_cap) {
        size_t new_cap = A075332_used_cap ? A075332_used_cap * 2 : 64;
        while (i >= new_cap) new_cap *= 2;
        uint8_t *tmp = (uint8_t *)realloc(A075332_used, new_cap);
        if (!tmp) exit(EXIT_FAILURE);
        memset(tmp + A075332_used_cap, 0, new_cap - A075332_used_cap);
        A075332_used = tmp;
        A075332_used_cap = new_cap;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A075332_seq_len < (size_t)n) {
        size_t r = A075332_next_r;
        A075332_ensure(r);
        while (A075332_used[r]) {
            ++r;
            A075332_ensure(r);
        }
        A075332_next_r = r + 1;

        size_t s = 2 * r + 1;
        for (;;) {
            A075332_ensure(s + r);
            if (!A075332_used[s] && !A075332_used[s + r] && !A075332_used[s - r])
                break;
            ++s;
        }
        A075332_used[r] = 1;
        A075332_used[s] = 1;
        A075332_used[s + r] = 1;
        A075332_used[s - r] = 1;

        if (A075332_seq_len >= A075332_seq_cap) {
            size_t nc = A075332_seq_cap ? A075332_seq_cap * 2 : 16;
            seq_t *tmp = mem_resize(seq_t, A075332_seq, nc);
            if (!tmp) exit(EXIT_FAILURE);
            A075332_seq = tmp;
            A075332_seq_cap = nc;
        }
        A075332_seq[A075332_seq_len++] = (seq_t)(s - r);
    }
    return A075332_seq[(size_t)n - 1];
}
