/*
 * A181723  "Early bird" numbers in A100208.
 * https://oeis.org/A181723
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   simulate A100208 (a(1)=1; a(k)=smallest unused m with
 *            m^2+a(k-1)^2 prime); output, in order of appearance, each value
 *            v found at position k < v
 * Range:     u8 n <= 4, u16 n <= 79, u32 n <= 111, u64 n <= 111,
 *            u128 n <= 111, big any n
 * Validated: partial, pass, 111 terms through n = 111 (2026-11-21)
 * Helpers:   is_prime_seq, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"
#include "../utils/mem.h"

static unsigned char *eb_seen = NULL;
static size_t eb_seen_cap = 0;
static uint64_t *eb_res = NULL;
static size_t eb_res_cap = 0;
static size_t eb_found = 0;
static uint64_t eb_pos = 0;
static uint64_t eb_prev = 0;
static uint64_t eb_low = 1;

static void eb_ensure_seen(size_t need)
{
    if (need < eb_seen_cap)
        return;
    size_t nc = eb_seen_cap ? eb_seen_cap * 2 : 1024;
    while (nc <= need)
        nc *= 2;
    unsigned char *t = (unsigned char *)realloc(eb_seen, nc);
    if (!t)
        exit(EXIT_FAILURE);
    memset(t + eb_seen_cap, 0, nc - eb_seen_cap);
    eb_seen = t;
    eb_seen_cap = nc;
}

static void eb_push(uint64_t v)
{
    if (eb_found >= eb_res_cap) {
        size_t nc = eb_res_cap ? eb_res_cap * 2 : 64;
        uint64_t *t = (uint64_t *)realloc(eb_res, nc * sizeof(uint64_t));
        if (!t)
            exit(EXIT_FAILURE);
        eb_res = t;
        eb_res_cap = nc;
    }
    eb_res[eb_found++] = v;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    if (eb_pos == 0) {
        eb_ensure_seen(2);
        eb_seen[1] = 1;
        eb_pos = 1;
        eb_prev = 1;
        eb_low = 2;
        /* position 1, value 1: 1 < 1 false */
    }
    while ((idx_t)eb_found < n) {
        uint64_t m = eb_low;
        for (;;) {
            eb_ensure_seen((size_t)m);
            if (!eb_seen[m]) {
                seq_t mm = (seq_t)m;
                seq_t pp = (seq_t)eb_prev;
                seq_t s = mm * mm + pp * pp;
                if (is_prime_seq(s))
                    break;
            }
            ++m;
        }
        eb_seen[m] = 1;
        while (eb_seen_cap > (size_t)eb_low && eb_seen[eb_low])
            ++eb_low;
        ++eb_pos;
        eb_prev = m;
        if (eb_pos < m)
            eb_push(m);
    }
    return (seq_t)eb_res[n - 1];
}
