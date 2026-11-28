/*
 * A181730  Fixed points in A100208.
 * https://oeis.org/A181730
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A100208(k) = k; A100208 is generated greedily
 *            (A100208(1) = 1, then the smallest unused m with m^2 +
 *            A100208(k-1)^2 prime) and its fixed points are collected by a
 *            search
 * Range:     u8 n <= 16, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A100208_val = NULL;   /* A100208(k) stored at [k-1]   */
static idx_t A100208_cap = 0;
static idx_t A100208_used = 0;
static unsigned char *A100208_seen = NULL;
static uint64_t A100208_seen_cap = 0;
static uint64_t A100208_low = 1;       /* smallest unused value       */

static uint64_t *fix_list = NULL;
static idx_t fix_cap = 0;
static idx_t fix_cnt = 0;

static void A100208_ensure_seen(uint64_t v)
{
    if (v < A100208_seen_cap)
        return;
    uint64_t nc = A100208_seen_cap ? A100208_seen_cap : 1024;
    while (nc <= v)
        nc *= 2;
    unsigned char *tmp = (unsigned char *)realloc(A100208_seen, (size_t)nc);
    if (!tmp)
        exit(EXIT_FAILURE);
    memset(tmp + A100208_seen_cap, 0, (size_t)(nc - A100208_seen_cap));
    A100208_seen = tmp;
    A100208_seen_cap = nc;
}

static void A100208_push(uint64_t v)
{
    if (A100208_used >= A100208_cap) {
        idx_t nc = A100208_cap ? A100208_cap * 2 : 1024;
        uint64_t *tmp = (uint64_t *)realloc(A100208_val, (size_t)nc * sizeof(uint64_t));
        if (!tmp)
            exit(EXIT_FAILURE);
        A100208_val = tmp;
        A100208_cap = nc;
    }
    A100208_val[A100208_used++] = v;
    A100208_ensure_seen(v);
    A100208_seen[v] = 1;
    while (1) {
        A100208_ensure_seen(A100208_low);
        if (!A100208_seen[A100208_low])
            break;
        ++A100208_low;
    }
}

static void fix_push(uint64_t k)
{
    if (fix_cnt >= fix_cap) {
        idx_t nc = fix_cap ? fix_cap * 2 : 256;
        uint64_t *tmp = (uint64_t *)realloc(fix_list, (size_t)nc * sizeof(uint64_t));
        if (!tmp)
            exit(EXIT_FAILURE);
        fix_list = tmp;
        fix_cap = nc;
    }
    fix_list[fix_cnt++] = k;
}

/* Compute the next term of A100208 and record it if it is a fixed point. */
static void A100208_next(void)
{
    uint64_t v;
    if (A100208_used == 0) {
        v = 1;
    } else {
        uint64_t prev = A100208_val[A100208_used - 1];
        uint64_t p2 = prev * prev;
        uint64_t m = A100208_low;
        for (;;) {
            A100208_ensure_seen(m);
            if (!A100208_seen[m] && ((m ^ prev) & 1) && is_prime_u64(m * m + p2))
                break;
            ++m;
        }
        v = m;
    }
    A100208_push(v);
    if (v == (uint64_t)A100208_used)
        fix_push(v);
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)0;
    while (fix_cnt < n)
        A100208_next();
    return (seq_t)fix_list[n - 1];
}
